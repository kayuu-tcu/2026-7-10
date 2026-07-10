#include <algorithm>
#include <cmath>

struct U238InitialQInput
{
    int q;
    const char* label;
    int color;
};

struct U238InitialQFit
{
    double mean = 0.0;
    double sigma = 0.0;
    double resolution = 0.0;
    double resolutionError = 0.0;
    bool ok = false;
};

const U238InitialQInput kU238InitialQInputs[] = {
    {90, "{}^{238}U^{90+}", kRed + 1},
    {91, "{}^{238}U^{91+}", kBlue + 1},
    {92, "{}^{238}U^{92+}", kGreen + 2}
};

TTree* U238InitialQOpenTree(const char* filename, TFile*& file)
{
    file = TFile::Open(filename);
    if (file == nullptr || file->IsZombie()) {
        Error("U238InitialQEdep", "Cannot open file: %s", filename);
        return nullptr;
    }

    TTree* tree = (TTree*)file->Get("tree");
    if (tree == nullptr) {
        Error("U238InitialQEdep", "Cannot find TTree named tree in %s", filename);
        file->Close();
        file = nullptr;
        return nullptr;
    }

    tree->SetAlias("Edep_sum",
                   "Edep0 + Edep1 + Edep2 + Edep3 + Edep4 + Edep5");
    return tree;
}

bool U238InitialQRange(TTree* tree, const TCut& cut, double& xMin, double& xMax)
{
    const Long64_t entries = tree->Draw("Edep_sum", cut, "goff");
    if (entries <= 0) {
        return false;
    }

    const double* values = tree->GetV1();
    double localMin = values[0];
    double localMax = values[0];
    for (Long64_t i = 1; i < entries; ++i) {
        localMin = std::min(localMin, values[i]);
        localMax = std::max(localMax, values[i]);
    }

    if (xMax <= xMin) {
        xMin = localMin;
        xMax = localMax;
    } else {
        xMin = std::min(xMin, localMin);
        xMax = std::max(xMax, localMax);
    }

    return true;
}

TH1D* U238InitialQMakeHist(TTree* tree,
                           const char* hname,
                           const TCut& cut,
                           int bins,
                           double xMin,
                           double xMax,
                           int color)
{
    delete gROOT->FindObject(hname);

    TH1D* h = new TH1D(hname, "", bins, xMin, xMax);
    tree->Draw(Form("Edep_sum>>%s", hname), cut, "goff");
    if (h->GetEntries() <= 0) {
        Warning("U238InitialQEdep", "No entries for %s", hname);
        delete h;
        return nullptr;
    }

    h->SetLineColor(color);
    h->SetMarkerColor(color);
    h->SetLineWidth(3);
    return h;
}

U238InitialQFit U238InitialQFitResolution(TH1D* h, const char* fname)
{
    U238InitialQFit result;
    if (h == nullptr || h->GetEntries() <= 0) {
        return result;
    }

    delete gROOT->FindObject(fname);

    const double peak = h->GetBinCenter(h->GetMaximumBin());
    const double rms = h->GetRMS();
    const double binWidth = h->GetXaxis()->GetBinWidth(1);
    double fitHalfWidth = 2.5 * rms;
    if (fitHalfWidth < 5.0 * binWidth) {
        fitHalfWidth = 5.0 * binWidth;
    }

    double fitMin = peak - fitHalfWidth;
    double fitMax = peak + fitHalfWidth;
    if (fitMin < h->GetXaxis()->GetXmin()) {
        fitMin = h->GetXaxis()->GetXmin();
    }
    if (fitMax > h->GetXaxis()->GetXmax()) {
        fitMax = h->GetXaxis()->GetXmax();
    }

    TF1* gaus = new TF1(fname, "gaus", fitMin, fitMax);
    gaus->SetParameters(h->GetMaximum(), peak, rms > 0.0 ? rms : binWidth);
    h->Fit(gaus, "QRLN");

    const double mean = gaus->GetParameter(1);
    const double sigma = fabs(gaus->GetParameter(2));
    const double meanErr = gaus->GetParError(1);
    const double sigmaErr = gaus->GetParError(2);

    if (mean > 0.0 && sigma > 0.0 && meanErr >= 0.0 && sigmaErr >= 0.0) {
        result.mean = mean;
        result.sigma = sigma;
        result.resolution = (sigma / mean) * 100.0;
        result.resolutionError = result.resolution *
            sqrt(pow(sigmaErr / sigma, 2) + pow(meanErr / mean, 2));
        result.ok = true;
    }

    delete gaus;
    return result;
}

void U238InitialQEdep(const char* filename = "Edeposit238U344MeV.root")
{
    gStyle->SetOptStat(0);

    const int nInputs = sizeof(kU238InitialQInputs) / sizeof(kU238InitialQInputs[0]);

    TFile* file = nullptr;
    TTree* tree = U238InitialQOpenTree(filename, file);
    if (tree == nullptr) {
        return;
    }

    double xMin = 0.0;
    double xMax = 0.0;

    for (int i = 0; i < nInputs; ++i) {
        const TCut cut = Form("Z == 92 && A == 238 && InitialQ == %d",
                              kU238InitialQInputs[i].q);
        const Long64_t entries = tree->GetEntries(cut);
        if (entries <= 0) {
            Error("U238InitialQEdep", "No entries for InitialQ=%d in %s",
                  kU238InitialQInputs[i].q, filename);
            return;
        }
        U238InitialQRange(tree, cut, xMin, xMax);
    }

    const double pad = 0.08 * (xMax - xMin);
    xMin -= pad;
    xMax += pad;
    if (xMin < 0.0) {
        xMin = 0.0;
    }

    TH1D* hists[nInputs] = {nullptr};
    U238InitialQFit fits[nInputs];
    double yMax = 0.0;

    for (int i = 0; i < nInputs; ++i) {
        const TCut cut = Form("Z == 92 && A == 238 && InitialQ == %d",
                              kU238InitialQInputs[i].q);
        hists[i] = U238InitialQMakeHist(tree,
                                        Form("h_U238InitialQ_%d", kU238InitialQInputs[i].q),
                                        cut,
                                        400,
                                        xMin,
                                        xMax,
                                        kU238InitialQInputs[i].color);
        if (hists[i] == nullptr) {
            return;
        }

        fits[i] = U238InitialQFitResolution(
            hists[i], Form("gaus_U238InitialQ_%d", kU238InitialQInputs[i].q));
        yMax = std::max(yMax, hists[i]->GetMaximum());

        if (fits[i].ok) {
            printf("InitialQ=%d entries=%.0f mean=%.6g sigma=%.6g resolution=%.4f +/- %.4f %%\n",
                   kU238InitialQInputs[i].q,
                   hists[i]->GetEntries(),
                   fits[i].mean,
                   fits[i].sigma,
                   fits[i].resolution,
                   fits[i].resolutionError);
        }
    }

    TCanvas* c1 = new TCanvas("c_U238InitialQEdep",
                              "238U energy loss by initial charge",
                              1000,
                              750);
    c1->SetGrid();

    hists[0]->SetTitle("{}^{238}U 344 MeV/u energy loss by initial charge;Edep;Counts");
    hists[0]->GetXaxis()->SetTitleSize(0.055);
    hists[0]->GetYaxis()->SetTitleSize(0.055);
    hists[0]->GetXaxis()->SetLabelSize(0.045);
    hists[0]->GetYaxis()->SetLabelSize(0.045);
    hists[0]->GetXaxis()->SetTitleOffset(0.90);
    hists[0]->GetYaxis()->SetTitleOffset(0.95);
    hists[0]->SetMaximum(1.22 * yMax);
    hists[0]->Draw("hist");

    for (int i = 1; i < nInputs; ++i) {
        hists[i]->Draw("hist same");
    }

    TLegend* leg = new TLegend(0.51, 0.62, 0.90, 0.88);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    leg->SetTextSize(0.038);

    for (int i = 0; i < nInputs; ++i) {
        TString label = kU238InitialQInputs[i].label;
        if (fits[i].ok) {
            label += Form("  #sigma/E = %.3f #pm %.3f%%",
                          fits[i].resolution,
                          fits[i].resolutionError);
        }
        leg->AddEntry(hists[i], label.Data(), "l");
    }
    leg->Draw();

    TLatex latex;
    latex.SetNDC();
    latex.SetTextSize(0.034);
    latex.DrawLatex(0.53, 0.57, "Resolution from Gaussian fit: #sigma/E #times 100%");
}
