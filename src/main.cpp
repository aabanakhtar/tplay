#include <iostream>
#include <memory>
#include <string>

#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include "ftxui/component/component.hpp"        
#include <ftxui/component/component_base.hpp>


#include "tplay.h"

int main(int argc, char** argv) {
    TPlayApplication player; 
    return player.Run();
}
