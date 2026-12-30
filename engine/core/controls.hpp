#pragma once
namespace alley {
struct Hints {
    const char16_t *confirm,*cancel,*action,*menu,*zoom;
    const char16_t *save,*load;
    const char16_t *resume,*unmute,*mute,*restart,*exit;
};
struct Input {
    float dx=0,dy=0;
    bool confirm=false,cancel=false,action=false,menu=false;
    bool zoomOut=false,zoomIn=false,quit=false;
    int tapX=-1,tapY=-1;
    bool quickSave=false;
};
}
