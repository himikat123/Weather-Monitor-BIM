#include <Arduino.h>
#include "FS.h"
#include <LittleFS.h>
#include "./webInterface.hpp"
#include "../state/state.hpp"

void WebInterface::_appendToFsList(const char* text) {
    size_t curLen = strlen(state.filesystem.list);
    if(curLen + 1 < sizeof(state.filesystem.list)) {
        strncat(state.filesystem.list, text, sizeof(state.filesystem.list) - curLen - 1);
    }
}

void WebInterface::_listAllFilesInDir(const char* dirname) {
    Dir dir = LittleFS.openDir(dirname);
    while(dir.next()) {
        String name = dir.fileName();
        if(dir.isDirectory()) {
            char sub[128];
            snprintf(sub, sizeof(sub), "%s%s/", dirname, name.c_str());
            _listAllFilesInDir(sub);
        } 
        else {
            if(name != "user.us") {
                _appendToFsList(dirname);
                _appendToFsList(name.c_str());
                _appendToFsList(":");
                char sizeBuf[16];
                snprintf(sizeBuf, sizeof(sizeBuf), "%u", (unsigned int)dir.fileSize());
                _appendToFsList(sizeBuf);
                _appendToFsList(",");
            }
        }
    }
}