#include "FS.h"
#include <LittleFS.h>
#include "./webInterface.hpp"
#include "../state/state.hpp"

void WebInterface::_fsInfoUpdate() {
    if(state.filesystem.fsInfoUpdate) {
        state.filesystem.list[0] = '\0';
        _listAllFilesInDir("/");

        FSInfo fs_info;
        if(LittleFS.info(fs_info)) {
            state.filesystem.total = fs_info.totalBytes;
            state.filesystem.free  = fs_info.totalBytes - fs_info.usedBytes;
        }

        state.filesystem.fsInfoUpdate = false;
        state.filesystem.updated = true;
    }
}