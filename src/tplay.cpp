#include "tplay.h"
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/canvas.hpp>
#include "util.h"
#include <format>

TPlayApplication::TPlayApplication() {

}

int TPlayApplication::Run() {
    auto screen = ftxui::ScreenInteractive::Fullscreen();

    auto playback = renderPreviewComponents(); 
    auto scrubber = renderTimelineComponents();

    auto player_container = ftxui::Container::Vertical({
        playback, scrubber
    });

    auto main_renderer = ftxui::Renderer(player_container, [&] {
        return ftxui::window(
            ftxui::text("Terminal Video Player v0.0.1") | ftxui::bold | ftxui::italic,
            ftxui::vbox({
                playback->Render() | ftxui::flex,
                ftxui::separator(),
                scrubber->Render(),
            }));
    });

    using namespace std::placeholders;
    main_renderer |= ftxui::CatchEvent(std::bind(&TPlayApplication::handleEvents, this, _1));

    screen.Loop(main_renderer);

    return 0;
}

ftxui::Component TPlayApplication::renderPreviewComponents() {
    return ftxui::Renderer([&] {
        return ftxui::canvas([=](ftxui::Canvas& can) {
            int width = can.width();
            int height = can.height(); 

            // TODO: load frames
            can.DrawPointCircleFilled(width/2, height/2, std::min(width, height) / 2);
        });
    });

}

ftxui::Component TPlayApplication::renderTimelineComponents() {
    using ftxui::Color; 
    auto scrubber = ftxui::Slider("Seek:", &app_state.timestamp, 0.f, app_state.duration, 1.f); 

    // captured by value to avoid dangling refs
    return ftxui::Renderer(scrubber, [scrubber, this] {
        // load in the current time values of the scrubber
        int h_curr, m_curr, s_curr; 
        TPlayUtils::secToMMHHSS(app_state.timestamp, h_curr, m_curr, s_curr);
        std::string formatted = std::format("{:02}:{:02}:{:02}", h_curr, m_curr, s_curr);

        return ftxui::vbox({
            ftxui::hbox({
                //  create the time scrubber data view
                ftxui::text(
                    "Current: " + formatted
                ) | ftxui::color(Color::Green), ftxui::filler(), ftxui::text("10:00:00") | ftxui::color(Color::Green) | ftxui::align_right
            }),
            scrubber->Render()
        });
    });
}

bool TPlayApplication::handleEvents(ftxui::Event event) {
    return false;
}
