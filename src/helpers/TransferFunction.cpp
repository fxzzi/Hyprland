#include "TransferFunction.hpp"
#include "../config/ConfigValue.hpp"
#include "../event/EventBus.hpp"
#include <string>
#include <unordered_map>

using namespace NTransferFunction;

static std::unordered_map<std::string, eTF> const table = {{"default", TF_DEFAULT}, {"0", TF_DEFAULT},       {"auto", TF_AUTO}, {"srgb", TF_SRGB},
                                                           {"3", TF_SRGB},          {"gamma22", TF_GAMMA22}, {"1", TF_GAMMA22}, {"gamma22force", TF_FORCED_GAMMA22},
                                                           {"2", TF_FORCED_GAMMA22}};

eTF                                               NTransferFunction::fromString(const std::string tfName) {
    auto it = table.find(tfName);
    if (it == table.end())
        return TF_GAMMA22;
    return it->second;
}

std::string NTransferFunction::toString(eTF tf) {
    for (const auto& [key, value] : table) {
        if (value == tf)
            return key;
    }
    return "";
}

// auto is only for monitor rules, to follow this option
static eTF fromGlobalString(const std::string& tfName) {
    const auto TF = fromString(tfName);
    return TF == TF_AUTO ? TF_GAMMA22 : TF;
}

eTF NTransferFunction::fromConfig() {
    static auto PSDREOTF = CConfigValue<Config::STRING>("render:cm_sdr_eotf");
    static auto sdrEOTF  = fromGlobalString(*PSDREOTF);
    static auto P        = Event::bus()->m_events.config.reloaded.listen([]() { sdrEOTF = fromGlobalString(*PSDREOTF); });

    return sdrEOTF;
}

// whether an srgb tagged source is decoded as gamma 2.2. v1 srgb is ambiguous and usually means gamma 2.2
bool NTransferFunction::decodeSRGBAsGamma22(bool v1SRGB) {
    switch (fromConfig()) {
        case TF_FORCED_GAMMA22: return true;
        case TF_GAMMA22: return v1SRGB;
        default: return false;
    }
}
