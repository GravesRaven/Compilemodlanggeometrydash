#include <Geode/Geode.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>
#include <regex>
#include <unordered_map>

using namespace geode::prelude;

// Textes qui contiennent des chiffres ou un nom
static const char* traduireModele(const char* texte) {
    static const std::vector<std::pair<std::regex, std::string>> modeles = {
        { std::regex("^New quests in: (.*)$"), "Nouvelles quetes dans : $1" },
        { std::regex("^New Daily Level in: (.*)$"), "Prochain niveau du jour : $1" },
        { std::regex("^New Weekly Demon in: (.*)$"), "Prochain demon de la semaine : $1" },
        { std::regex("^(\\d+) backups, (.*)$"), "$1 sauvegardes, $2" },
        { std::regex("^Collect (\\d+) Stars/Moons\\.$"), "Obtiens $1 etoiles/lunes." },
        { std::regex("^Collect (\\d+) Mana Orbs\\.$"), "Obtiens $1 orbes de mana." },
        { std::regex("^Collect (\\d+) Silver Coins\\.$"), "Obtiens $1 pieces d'argent." },
        { std::regex("^(\\d+) to (\\d+) of (\\d+)$"), "$1 a $2 sur $3" },
        { std::regex("^By (.+)$"), "Par $1" },
    };
    static std::string resultat;
    for (auto const& [modele, remplacement] : modeles) {
        if (std::regex_match(texte, modele)) {
            resultat = std::regex_replace(std::string(texte), modele, remplacement);
            return resultat.c_str();
        }
    }
    return texte;
}

static const char* traduire(const char* texte) {
    static auto table = [] {
        std::unordered_map<std::string, std::string> t;
        auto json = file::readJson(Mod::get()->getResourcesDir() / "fr.json");
        if (!json) {
            log::error("fr.json illisible");
            return t;
        }
        auto racine = json.unwrap();
        for (auto const& val : racine) {
            auto cle = val.getKey();
            auto s = val.asString();
            if (cle && s) t[*cle] = s.unwrap();
        }
        return t;
    }();
    if (!texte) return texte;
    auto it = table.find(texte);
    return it == table.end() ? traduireModele(texte) : it->second.c_str();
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
