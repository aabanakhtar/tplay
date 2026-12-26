#ifndef STATE_H
#define STATE_H

struct TPlayState { 
    // Video Playback 
    int timestamp;
    float speed_multiplier; 
    int duration = 10000; 
    bool active; 
};

#endif //STATE_H