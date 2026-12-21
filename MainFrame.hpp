#ifndef MAINFRAME_HPP
#define MAINFRAME_HPP

#include <wx/wx.h>
#include <queue>
#include "File.hpp"

class MainFrame : public wxFrame {

public:
    MainFrame(const wxString& title);

private:
    void OnOpenFile(wxCommandEvent& event);
    void OnConvert(wxCommandEvent& event);
    void OnFormatChoice(wxCommandEvent& event);
    void OnMediaTypeChoice(wxCommandEvent& event);

    std::queue<File> filesToProcess;
    Format newFormat;
    unsigned int instances;
    wxButton* openFileButton;
    wxButton* convertButton;
    wxChoice* formatChoice;
    wxGauge* progressGauge;
};

#endif
