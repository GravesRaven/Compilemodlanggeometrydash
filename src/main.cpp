#include <Geode/Geode.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>
#include <fstream>

using namespace geode::prelude;

static const char* traduire(const char* texte) {
    static auto table = [] {
        std::unordered_map<std::string, std::string> t;
        std::ifstream f(Mod::get()->getResourcesDir() / "fr.json");
        auto json = matjson::parse(f);
        if (!json) { log::error("fr.json illisible"); return t; }
        for (auto& [cle, val] : json.unwrap()) {
            if (auto s = val.asString()) t[cle] = s.unwrap();
        }
        return t;
    }();
    if (!texte) return texte;
    auto it = table.find(texte);
    return it == table.end() ? texte : it->second.c_str();
}

class $modify(CCLabelBMFont) {
    bool initWithString(char const* str, char const* police, float largeur,
                        CCTextAlignment align, CCPoint decalage) {
        return CCLabelBMFont::initWithString(traduire(str), police, largeur, align, decalage);
    }
    void setString(char const* str, bool maj) {
        CCLabelBMFont::setString(traduire(str), maj);
    }
};
