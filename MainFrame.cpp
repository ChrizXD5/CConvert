#include "MainFrame.hpp"
#include "Converter.hpp"

#ifdef DEBUG
    #include <iostream>
#endif

//
wxArrayString getFormats(int type) {
    wxArrayString formats;

    for (int i = 0; i < Format::Formats.size(); ++i)
    {
        if (Format::Formats[i].getType() == type) {
            formats.Add('.' + Format::Formats[i].getExtension());
        }
    }

    return formats;
}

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

    // Format select choice
    wxArrayString choices = getFormats(Format::AUDIO);
    wxChoice* formatChoice = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxSize(100, 30), choices);
    formatChoice->Bind(wxEVT_CHOICE, &MainFrame::OnFormatChoice, this);

    wxBoxSizer* bottomSizer = new wxBoxSizer(wxHORIZONTAL);
    wxSizerFlags bottomFlags = wxSizerFlags().Bottom().Border(wxALL, 20).Proportion(1);
    bottomSizer->Add(openFileButton, bottomFlags);
    bottomSizer->Add(convertButton, bottomFlags);

    wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
    wxSizerFlags flags = wxSizerFlags().Center().Border(wxALL, 30).Proportion(0);
    sizer->Add(progressGauge, flags);
    sizer->Add(formatChoice, flags);
    sizer->Add(bottomSizer, wxSizerFlags().Expand());

    SetSizerAndFit(sizer);
    CreateStatusBar();
}

void MainFrame::OnFormatChoice(wxCommandEvent& event) {
    wxString text = event.GetString();
    newFormat = Format(text.ToStdString());
    #ifdef DEBUG
        wxLogStatus("Selected " + newFormat.getExtension());
    #endif
}

void MainFrame::OnOpenFile(wxCommandEvent& event) {
    wxFileDialog openFileDialog(this, _("Open File"));
    if (openFileDialog.ShowModal() == wxID_CANCEL)
        return; // user cancelled
    wxString path = openFileDialog.GetPath();
    #ifdef DEBUG
        std::cout << path.ToStdString();
    #endif

    // place file into the queue
    filesToProcess.push(File(path.ToStdString()));
}

void MainFrame::OnConvert(wxCommandEvent& event) {
    wxLogStatus("Converting " + std::to_string(filesToProcess.size()) + " file(s) to " + newFormat.getExtension());
    
    while (!filesToProcess.empty())
    {
        Converter::convert(filesToProcess.front(), newFormat);
        filesToProcess.pop();
    }

    wxLogStatus("Done");
}
