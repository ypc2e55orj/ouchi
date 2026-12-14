#include "sample_home.h"

namespace ouchi {
Home sampleHome() {
    constexpr auto devices = LR"([
        {"id":"a","newest_events":{"te":{"val":0},"hu":{"val":40},"il":{"val":0}}},
        {"id":"b","online":false,"newest_events":null}
    ])";

    constexpr auto appliances = LR"([
        {
            "id":"1", "device":{"id":"a"},
            "aircon":{"tempUnit":"c","range":{"modes":{
                "cool":{"temp":["23","23.5","24"],"vol":["auto","1"],"dir":["swing"],"dirh":["2"]},
                "warm":{"temp":["24","25","26"]},
                "dry":{"temp":null,"vol":null}
            }}},
            "settings":{"mode":"cool","temp":"23.5","vol":"1","dir":"swing","dirh":"2","button":"power-off"}
        },
        {"id":"2","device":{"id":"a"},"type":"LIGHT","light":{"buttons":[{"name":"a+b & c","label":"A"}]}},
        {"id":"3","device":{"id":"b"},"type":"TV","tv":{"buttons":[{"name":"off"}]},
         "signals":[{"name":"B","id":"11"}]},
        {"id":"4","device":null,"signals":null}
    ])";

    return parseHome(devices, appliances);
}

} // namespace ouchi
