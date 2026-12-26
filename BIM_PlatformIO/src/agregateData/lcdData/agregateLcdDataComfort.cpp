#include "agregateLcdData.hpp"

#include "../../config/config.hpp"
#include "../../languages/languages.hpp"
#include "../../state/state.hpp"

String AgregateLcdData::comfort() {
    String comfort = "";
    if(config.display.source.descr() == 1) {
        comfort = lang.comfort(state.comfort);
    }
    return comfort;
}