#include "MainFrame.hpp"
#include "Converter.hpp"
#include <thread>
#include <vector>
#include <stdexcept>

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
    openFileButton = new wxButton(this, wxID_ANY, "Open file", wxDefaultPosition, wxSize(150, 75));
    openFileButton->Bind(wxEVT_BUTTON, &MainFrame::OnOpenFile, this);
    
    // Convert button
    convertButton = new wxButton(this, wxID_ANY, "Convert", wxDefaultPosition, wxSize(150, 75));
    convertButton->Bind(wxEVT_BUTTON, &MainFrame::OnConvert, this);

    // Progress bar
    progressGauge = new wxGauge(this, wxID_ANY, 100);

    // Media type
    wxArrayString mediaTypeChoices;
    mediaTypeChoices.Add("Video");
    mediaTypeChoices.Add("Audio");
    mediaTypeChoices.Add("Image");
    wxChoice* mediaTypeChoice = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxSize(100, 30), mediaTypeChoices);
    mediaTypeChoice->Bind(wxEVT_CHOICE, &MainFrame::OnMediaTypeChoice, this);

    // Format selection choice
    formatChoice = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxSize(100, 30));
    formatChoice->Bind(wxEVT_CHOICE, &MainFrame::OnFormatChoice, this);

    wxBoxSizer* bottomSizer = new wxBoxSizer(wxHORIZONTAL);
    wxSizerFlags bottomFlags = wxSizerFlags().Bottom().Border(wxALL, 20).Proportion(1);
    bottomSizer->Add(openFileButton, bottomFlags);
    bottomSizer->Add(convertButton, bottomFlags);

    wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
    wxSizerFlags flags = wxSizerFlags().Center().Border(wxALL, 30).Proportion(0);
    sizer->Add(progressGauge, flags);
    sizer->Add(mediaTypeChoice, flags);
    sizer->Add(formatChoice, flags);
    sizer->Add(bottomSizer, wxSizerFlags().Expand());

    SetSizerAndFit(sizer);
    CreateStatusBar();
}

void MainFrame::OnMediaTypeChoice(wxCommandEvent& event) {
    std::string text = event.GetString().ToStdString();
    int mediaType;
    switch (text[0])
    {
        case 'V':
        mediaType = Format::VIDEO;
        break;

        case 'A':
        mediaType = Format::AUDIO;
        break;

        case 'I':
        mediaType = Format::IMAGE;
        break;

        default:
        throw std::invalid_argument("Unknown media type selected");
        break;
    }

    // updates available formats
    formatChoice->Set(getFormats(mediaType));
    newFormat = Format();

    return;
}

// When a format is select the newFormat variable is
// updated to reflect the change.
void MainFrame::OnFormatChoice(wxCommandEvent& event) {
    wxString text = event.GetString();
    newFormat = Format(text.ToStdString());
    #ifdef DEBUG
        SetStatusText("Selected " + newFormat.getExtension());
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
    // ensure a format is selected
    if (newFormat.getExtension().empty())
    {
        SetStatusText("Error: Select a format to convert too");
        return;
    }

    SetStatusText("Converting " + std::to_string(filesToProcess.size()) + " file(s) to " + newFormat.getExtension());

    progressGauge->SetValue(0);
    openFileButton->Disable();
    convertButton->Disable();

    int totalFiles = filesToProcess.size();
    int totalProcessed = 0;

    // runs on the GUI thread when the work is done
    auto onDone = [this]() {
        openFileButton->Enable();
        convertButton->Enable();
        SetStatusText("Done");
        progressGauge->SetValue(100);
    };

    // runs on the worker thread
    auto doWork = [this]() {

        while (!filesToProcess.empty())
        {
            Converter::convert(filesToProcess.front(), newFormat);
            filesToProcess.pop();
        }
    };

    std::thread([this, doWork, onDone]() {
        doWork();
        CallAfter(onDone);
    }).detach();
}
