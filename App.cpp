#include "App.hpp"
#include "MainFrame.hpp"

// entry point
wxIMPLEMENT_APP(App);

bool App::OnInit() {
    MainFrame* mainFrame = new MainFrame("CConvert");
    mainFrame->SetClientSize(500, 400);
    mainFrame->Center();
    mainFrame->Show();
    return true;
}
