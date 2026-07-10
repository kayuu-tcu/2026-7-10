#include <cmath>
#include <cstring>
#include <vector>

const int kChargeEnergyZMin = 25;
const int kChargeEnergyZMax = 60;
const char* kChargeEnergyBranch = "QFinal";

const char* kChargeEnergyFiles[] = {
    "Edeposit_F3_160MeV.root",
    "Edeposit_F3_200MeV.root",
    "Edeposit_F3_250MeV.root",
    "Edeposit_F3_300MeV.root"
};

const double kChargeEnergyValues[] = {
    160.0,
    200.0,
    250.0,
    300.0
};

const char* ChargeEnergySymbol(int z)
{
    const char* symbols[] = {
        "",
        "H", "He", "Li", "Be", "B", "C", "N", "O", "F", "Ne",
        "Na", "Mg", "Al", "Si", "P", "S", "Cl", "Ar", "K", "Ca",
        "Sc", "Ti", "V", "Cr", "Mn", "Fe", "Co", "Ni", "Cu", "Zn",
        "Ga", "Ge", "As", "Se", "Br", "Kr", "Rb", "Sr", "Y", "Zr",
        "Nb", "Mo", "Tc", "Ru", "Rh", "Pd", "Ag", "Cd", "In", "Sn",
        "Sb", "Te", "I", "Xe", "Cs", "Ba", "La", "Ce", "Pr", "Nd",
        "Pm", "Sm", "Eu", "Gd", "Tb", "Dy", "Ho", "Er", "Tm", "Yb",
        "Lu", "Hf", "Ta", "W", "Re", "Os", "Ir", "Pt", "Au", "Hg",
        "Tl", "Pb", "Bi", "Po", "At", "Rn", "Fr", "Ra", "Ac", "Th",
        "Pa", "U", "Np", "Pu"
    };

    if (z < 1 || z >= (int)(sizeof(symbols) / sizeof(symbols[0]))) {
        return "";
    }
    return symbols[z];
}

TTree* ChargeEnergyOpenTree(const char* filename, TFile*& file)
{
    file = TFile::Open(filename);
    if (file == nullptr || file->IsZombie()) {
        Error("ChargeEnergy", "Cannot open file: %s", filename);
        return nullptr;
    }

    TTree* tree = (TTree*)file->Get("tree");
    if (tree == nullptr) {
        Error("ChargeEnergy", "Cannot find TTree named tree in %s", filename);
        file->Close();
        file = nullptr;
        return nullptr;
    }

    return tree;
}

bool ChargeEnergyMean(TTree* tree,
                      int z,
                      const char* branch,
                      double& mean,
                      double& error,
                      Long64_t& entries)
{
    if (tree == nullptr || branch == nullptr || strlen(branch) == 0) {
        return false;
    }

    if (tree->GetBranch(branch) == nullptr) {
        Error("ChargeEnergy", "Cannot find branch: %s", branch);
        return false;
    }

    TCut cut = Form("Z == %d && %s >= 0", z, branch);
    entries = tree->Draw(branch, cut, "goff");
    if (entries <= 0) {
        return false;
    }

    const double* values = tree->GetV1();
    double sum = 0.0;
    double sum2 = 0.0;
    for (Long64_t i = 0; i < entries; ++i) {
        sum += values[i];
        sum2 += values[i] * values[i];
    }

    mean = sum / entries;
    const double variance = sum2 / entries - mean * mean;
    const double rms = variance > 0.0 ? sqrt(variance) : 0.0;
    error = rms / sqrt((double)entries);
    return true;
}

bool ChargeEnergyFullStripRatio(TTree* tree,
                                int z,
                                const char* branch,
                                double& ratio,
                                double& error)
{
    ratio = 0.0;
    error = 0.0;
    if (tree == nullptr || branch == nullptr || strlen(branch) == 0) {
        return false;
    }

    if (tree->GetBranch(branch) == nullptr) {
        Error("ChargeEnergy", "Cannot find branch: %s", branch);
        return false;
    }

    const Long64_t total =
        tree->GetEntries(Form("Z == %d && %s >= 0", z, branch));
    if (total <= 0) {
        return false;
    }

    const Long64_t stripped =
        tree->GetEntries(Form("Z == %d && %s == %d", z, branch, z));

    const double p = (double)stripped / (double)total;
    ratio = 100.0 * p;
    error = 100.0 * sqrt(p * (1.0 - p) / (double)total);
    return true;
}

TGraphErrors* ChargeEnergyGraphForZ(int z,
                                    const char* branch,
                                    const char* const files[],
                                    const double energies[],
                                    int nFiles)
{
    std::vector<double> x;
    std::vector<double> y;
    std::vector<double> ex;
    std::vector<double> ey;

    for (int i = 0; i < nFiles; ++i) {
        TFile* file = nullptr;
        TTree* tree = ChargeEnergyOpenTree(files[i], file);
        if (tree == nullptr) {
            continue;
        }

        double mean = 0.0;
        double error = 0.0;
        double fullStripRatio = 0.0;
        double fullStripError = 0.0;
        Long64_t entries = 0;
        if (ChargeEnergyMean(tree, z, branch, mean, error, entries)
            && ChargeEnergyFullStripRatio(tree, z, branch, fullStripRatio, fullStripError)) {
            x.push_back(energies[i]);
            y.push_back(fullStripRatio);
            ex.push_back(0.0);
            ey.push_back(fullStripError);
        }

        file->Close();
    }

    if (x.empty()) {
        return nullptr;
    }

    return new TGraphErrors(x.size(), &x[0], &y[0], &ex[0], &ey[0]);
}

void ChargeEnergyStyle(TGraph* graph, int index)
{
    const int colors[] = {
        kBlack, kRed + 1, kBlue + 1, kGreen + 2, kMagenta + 1,
        kOrange + 7, kCyan + 2, kViolet + 1, kGray + 2
    };
    const int markers[] = {20, 21, 22, 23, 24, 25, 26, 27, 28};
    const int nStyle = sizeof(colors) / sizeof(colors[0]);

    graph->SetLineColor(colors[index % nStyle]);
    graph->SetMarkerColor(colors[index % nStyle]);
    graph->SetMarkerStyle(markers[index % nStyle]);
    graph->SetMarkerSize(0.9);
    graph->SetLineWidth(2);
}

void ChargeEnergy(int z,
                  const char* branch = "QFinal")
{
    const int nFiles = sizeof(kChargeEnergyFiles) / sizeof(kChargeEnergyFiles[0]);
    TGraphErrors* graph =
        ChargeEnergyGraphForZ(z, branch, kChargeEnergyFiles, kChargeEnergyValues, nFiles);
    if (graph == nullptr) {
        return;
    }

    gStyle->SetOptStat(0);
    TCanvas* c1 = new TCanvas("c_ChargeEnergy_one",
                              "Fully stripped ratio vs energy",
                              850,
                              650);
    c1->SetGrid();

    TString title = Form("Z=%d", z);
    title += Form(";Energy (MeV/u);Fully stripped ratio (%%)");

    ChargeEnergyStyle(graph, 0);
    graph->SetTitle(title);
    graph->Draw("AP");
}

void ChargeEnergyCurves(int zMin = 40,
                        int zMax = 90,
                        const char* branch = "QFinal")
{
    const int nFiles = sizeof(kChargeEnergyFiles) / sizeof(kChargeEnergyFiles[0]);
    gStyle->SetOptStat(0);

    TCanvas* c1 = new TCanvas("c_ChargeEnergy_curves",
                              "Charge state curves",
                              1050,
                              720);
    c1->SetGrid();
    c1->SetRightMargin(0.24);

    TMultiGraph* mg = new TMultiGraph();
    TLegend* leg = new TLegend(0.78, 0.10, 0.99, 0.90);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    leg->SetNColumns(2);

    int drawn = 0;
    for (int z = zMin; z <= zMax; ++z) {
        TGraphErrors* graph =
            ChargeEnergyGraphForZ(z, branch, kChargeEnergyFiles, kChargeEnergyValues, nFiles);
        if (graph == nullptr) {
            continue;
        }

        ChargeEnergyStyle(graph, drawn);
        mg->Add(graph, "LP");

        TString label = Form("Z=%d", z);
        leg->AddEntry(graph, label.Data(), "lp");
        ++drawn;
    }

    if (drawn == 0) {
        delete leg;
        delete mg;
        return;
    }

    mg->SetTitle("Fully stripped ratio in last segment;Energy (MeV/u);Fully stripped ratio (%)");
    mg->Draw("A");
    leg->Draw();
}

void ChargeEnergyMap(int zMin = 40,
                     int zMax = 90,
                     const char* branch = "QFinal")
{
    const int nFiles = sizeof(kChargeEnergyFiles) / sizeof(kChargeEnergyFiles[0]);
    const int nZ = zMax - zMin + 1;
    if (nZ <= 0) {
        Error("ChargeEnergy", "Bad Z range: %d..%d", zMin, zMax);
        return;
    }

    gStyle->SetOptStat(0);
    gStyle->SetPaintTextFormat(".1f");

    TGraph2D* graph = new TGraph2D();
    graph->SetName("g_ChargeEnergy_map");
    graph->SetTitle("Fully stripped ratio in last segment;Energy (MeV/u);Z;Fully stripped ratio (%)");
    int point = 0;

    for (int i = 0; i < nFiles; ++i) {
        TFile* file = nullptr;
        TTree* tree = ChargeEnergyOpenTree(kChargeEnergyFiles[i], file);
        if (tree == nullptr) {
            continue;
        }

        for (int z = zMin; z <= zMax; ++z) {
            double mean = 0.0;
            double error = 0.0;
            double fullStripRatio = 0.0;
            double fullStripError = 0.0;
            Long64_t entries = 0;
            if (ChargeEnergyMean(tree, z, branch, mean, error, entries)
                && ChargeEnergyFullStripRatio(tree, z, branch, fullStripRatio, fullStripError)) {
                graph->SetPoint(point, kChargeEnergyValues[i], z, fullStripRatio);
                ++point;
            }
        }

        file->Close();
    }

    if (point == 0) {
        delete graph;
        return;
    }

    TCanvas* c1 = new TCanvas("c_ChargeEnergy_map",
                              "Charge state map",
                              900,
                              1100);
    c1->SetRightMargin(0.16);
    c1->SetLeftMargin(0.12);
    graph->SetMarkerStyle(20);
    graph->SetMarkerSize(1.2);
    graph->Draw("PCOLZ");
}

void ChargeEnergy()
{
    ChargeEnergyMap(kChargeEnergyZMin, kChargeEnergyZMax, kChargeEnergyBranch);
    ChargeEnergyCurves(kChargeEnergyZMin, kChargeEnergyZMax, kChargeEnergyBranch);
}
