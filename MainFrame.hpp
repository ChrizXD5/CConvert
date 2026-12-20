#ifndef MAINFRAME_HPP
#define MAINFRAME_HPP

#include <wx/wx.h>
#include <queue>

class MainFrame : public wxFrame {

public:
    MainFrame(const wxString& title);

private:
    void OnOpenFile(wxCommandEvent& event);
    void OnConvert(wxCommandEvent& event);

};

#endif
