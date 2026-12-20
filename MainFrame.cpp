#include "MainFrame.hpp"

#define DEBUG

#ifdef DEBUG
    #include <iostream>
#endif

MainFrame::MainFrame(const wxString& title) 
: wxFrame(nullptr, wxID_ANY, title) {
    
    // Open file button
    wxButton* openFileButton = new wxButton(this, wxID_ANY, "Open file", wxDefaultPosition, wxSize(150, 75));
    openFileButton->Bind(wxEVT_BUTTON, &MainFrame::OnOpenFile, this);
    
    // Convert button
    wxButton* convertButton = new wxButton(this, wxID_ANY, "Convert", wxDefaultPosition, wxSize(150, 75));
    convertButton->Bind(wxEVT_BUTTON, &MainFrame::OnConvert, this);

    // Progress bar
    wxGauge* progressGauge = new wxGauge(this, wxID_ANY, 100);
    progressGauge->SetValue(30);

    wxBoxSizer* bottomSizer = new wxBoxSizer(wxHORIZONTAL);
    wxSizerFlags bottomFlags = wxSizerFlags().Bottom().Border(wxALL, 20).Proportion(1);
    bottomSizer->Add(openFileButton, bottomFlags);
    bottomSizer->Add(convertButton, bottomFlags);

    wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
    wxSizerFlags flags = wxSizerFlags().Center().Border(wxALL, 30).Proportion(1);
    sizer->Add(progressGauge, flags);
    sizer->Add(bottomSizer, wxSizerFlags().Expand());

    SetSizerAndFit(sizer);
    // CreateStatusBar();
}

void MainFrame::OnOpenFile(wxCommandEvent& event) {
    wxFileDialog openFileDialog(this, _("Open File"));
    if (openFileDialog.ShowModal() == wxID_CANCEL)
        return; // user cancelled
    wxString path = openFileDialog.GetPath();
    #ifdef DEBUG
        std::cout << path.ToStdString();
    #endif
}

void MainFrame::OnConvert(wxCommandEvent& event) {
    
}
