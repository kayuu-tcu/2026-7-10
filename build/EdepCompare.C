#include <algorithm>

const char* kEdepCompareCCFile = "Edeposit_F3_250MeV.root";
const char* kEdepCompareNoCCFile = "Edeposit_F3IC.root";
const int kEdepCompareZ = 55;

struct EdepCompareInput
{
    const char* filename;
    const char* label;
    int color;
};

struct EdepCompareFit
{
    double mean = 0.0;
    double sigma = 0.0;
    double resolution = 0.0;
    double resolutionError = 0.0;
    bool ok = false;
};

TTree* EdepCompareOpenTree(const char* filename, TFile*& file)
{
    file = TFile::Open(filename);
    if (file == nullptr || file->IsZombie()) {
        Error("EdepCompare", "Cannot open file: %s", filename);
        return nullptr;
    }

    TTree* tree = (TTree*)file->Get("tree");
    if (tree == nullptr) {
        Error("EdepCompare", "Cannot find TTree named tree in %s", filename);
        file->Close();
        file = nullptr;
        return nullptr;
    }

    tree->SetAlias("Edep_sum",
                   "Edep0 + Edep1 + Edep2 + Edep3 + Edep4 + Edep5");
    return tree;
}

bool EdepCompareRange(TTree* tree, const TCut& cut, double& xMin, double& xMax)
{
    Long64_t entries = tree->Draw("Edep_sum", cut, "goff");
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

void EdepComparePrintZCounts(TTree* tree, const char* label, int zMin = 25, int zMax = 60)
{
    printf("\nAvailable Z in %s:\n", label);
    for (int z = zMin; z <= zMax; ++z) {
        Long64_t entries = tree->GetEntries(Form("Z == %d", z));
        if (entries > 0) {
            printf("  Z=%d  entries=%lld\n", z, entries);
        }
    }
}

TH1D* EdepCompareMakeHist(TTree* tree,
                          const char* hname,
                          const TCut& cut,
                          int bins,
                          double xMin,
                          double xMax,
                          int color,
                          bool normalize)
{
    delete gROOT->FindObject(hname);

    TH1D* h = new TH1D(hname, "", bins, xMin, xMax);
    tree->Draw(Form("Edep_sum>>%s", hname), cut, "goff");

    if (h->GetEntries() <= 0) {
        Warning("EdepCompare", "No entries for %s", hname);
        delete h;
        return nullptr;
    }

    if (normalize && h->Integral() > 0.0) {
        h->Scale(1.0 / h->Integral());
    }

    h->SetLineColor(color);
    h->SetMarkerColor(color);
    h->SetLineWidth(3);
    return h;
}

EdepCompareFit EdepCompareFitResolution(TH1D* h, const char* fname)
{
    EdepCompareFit result;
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

void EdepCompare(int z = kEdepCompareZ, bool normalize = true)
{
    gStyle->SetOptStat(0);

    EdepCompareInput inputs[] = {
        {kEdepCompareCCFile, "F3 250 MeV with CC", kRed},
        {kEdepCompareNoCCFile, "F3IC no CC", kBlue}
    };

    const TCut cut = Form("Z == %d", z);
    TFile* files[2] = {nullptr, nullptr};
    TTree* trees[2] = {nullptr, nullptr};

    double xMin = 0.0;
    double xMax = 0.0;

    for (int i = 0; i < 2; ++i) {
        trees[i] = EdepCompareOpenTree(inputs[i].filename, files[i]);
        if (trees[i] == nullptr) {
            return;
        }
        Long64_t selected = trees[i]->GetEntries(Form("Z == %d", z));
        if (selected <= 0) {
            Error("EdepCompare", "No Z=%d entries in %s", z, inputs[i].filename);
            EdepComparePrintZCounts(trees[i], inputs[i].filename);
            return;
        }
        if (!EdepCompareRange(trees[i], cut, xMin, xMax)) {
            Error("EdepCompare", "No Edep_sum entries for Z=%d in %s", z, inputs[i].filename);
            return;
        }
    }

    const double pad = 0.08 * (xMax - xMin);
    xMin -= pad;
    xMax += pad;
    if (xMin < 0.0) {
        xMin = 0.0;
    }

    TH1D* hCC = EdepCompareMakeHist(trees[0],
                                    "h_EdepCompare_CC",
                                    cut,
                                    400,
                                    xMin,
                                    xMax,
                                    inputs[0].color,
                                    normalize);
    TH1D* hNoCC = EdepCompareMakeHist(trees[1],
                                      "h_EdepCompare_NoCC",
                                      cut,
                                      400,
                                      xMin,
                                      xMax,
                                      inputs[1].color,
                                      normalize);

    if (hCC == nullptr || hNoCC == nullptr) {
        return;
    }

    EdepCompareFit fitCC = EdepCompareFitResolution(hCC, "gaus_EdepCompare_CC");
    EdepCompareFit fitNoCC = EdepCompareFitResolution(hNoCC, "gaus_EdepCompare_NoCC");

    if (fitCC.ok) {
        printf("%s: mean=%.6g sigma=%.6g resolution=%.4f +/- %.4f %%\n",
               inputs[0].label,
               fitCC.mean,
               fitCC.sigma,
               fitCC.resolution,
               fitCC.resolutionError);
    }
    if (fitNoCC.ok) {
        printf("%s: mean=%.6g sigma=%.6g resolution=%.4f +/- %.4f %%\n",
               inputs[1].label,
               fitNoCC.mean,
               fitNoCC.sigma,
               fitNoCC.resolution,
               fitNoCC.resolutionError);
    }

    TCanvas* c1 = new TCanvas("c_EdepCompare",
                              "Edep Compare",
                              1000,
                              750);
    c1->SetGrid();

    TString yTitle = normalize ? "Normalized counts" : "Counts";
    hCC->SetTitle(Form("Z=%d Edep;Energy loss;%s",
                       z,
                       yTitle.Data()));
    hCC->GetXaxis()->SetTitleSize(0.055);
    hCC->GetYaxis()->SetTitleSize(0.055);
    hCC->GetXaxis()->SetLabelSize(0.045);
    hCC->GetYaxis()->SetLabelSize(0.045);
    hCC->GetXaxis()->SetTitleOffset(0.90);
    hCC->GetYaxis()->SetTitleOffset(0.95);

    const double yMax = 1.15 * std::max(hCC->GetMaximum(), hNoCC->GetMaximum());
    hCC->SetMaximum(yMax);
    hCC->Draw("hist");
    hNoCC->Draw("hist same");

    TLegend* leg = new TLegend(0.48, 0.68, 0.90, 0.88);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    leg->SetTextSize(0.042);
    TString labelCC = inputs[0].label;
    TString labelNoCC = inputs[1].label;
    if (fitCC.ok) {
        labelCC += Form("  %.3f #pm %.3f%%", fitCC.resolution, fitCC.resolutionError);
    }
    if (fitNoCC.ok) {
        labelNoCC += Form("  %.3f #pm %.3f%%", fitNoCC.resolution, fitNoCC.resolutionError);
    }
    leg->AddEntry(hCC, labelCC.Data(), "l");
    leg->AddEntry(hNoCC, labelNoCC.Data(), "l");
    leg->Draw();
}

void EdepCompare(bool normalize)
{
    EdepCompare(kEdepCompareZ, normalize);
}
