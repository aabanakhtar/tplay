#ifndef TPLAY_H
#define TPLAY_H

#include "state.h"
#include <ftxui/component/component_base.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/dom/elements.hpp>

class TPlayApplication {
public: 
    explicit TPlayApplication();
    int Run();

private:
    ftxui::Component renderPreviewComponents();
    ftxui::Component renderTimelineComponents();

    bool handleEvents(ftxui::Event event);

private:
    TPlayState app_state;
    ftxui::Component root;  

};

#endif // TPLAY_H