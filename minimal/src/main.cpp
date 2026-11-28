#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <random>

using namespace geode::prelude;

static const std::vector<std::string> WORDS = {
    "hippopotomonstrosesquipedaliophobia",
    "supercalifragilisticexpialidocious",
    "Llanfairpwllgwyngyllgogerychwyrndrobwllllantysiliogogogoch",
    "otorhinolaryngologist",
    "radioimmunoelectrophoresis",
    "pneumonoultramicroscopicsilicovolcanoconiosis",
    "floccinaucinihilipilification",
    "antidisestablishmentarianism",
    "electroencephalographically",
    "psychoneuroendocrinological",
    "dichlorodifluoromethane",
    "incomprehensibilities"
};

class $modify(LongWordPlayer, PlayerObject) {
    bool pushButton(PlayerButton btn) {
        bool result = PlayerObject::pushButton(btn);

        auto pl = PlayLayer::get();
        if (btn == PlayerButton::Jump && pl && pl->getUILayer()) {
            static std::mt19937 rng(std::random_device{}());
            std::uniform_int_distribution<size_t> pick(0, WORDS.size() - 1);

            auto ui = pl->getUILayer();

            // remove the old word if it's still on screen
            if (auto old = ui->getChildByID("long-word-label")) {
                old->removeFromParent();
            }

            auto win = CCDirector::get()->getWinSize();
            auto label = CCLabelBMFont::create(WORDS[pick(rng)].c_str(), "bigFont.fnt");
            label->limitLabelWidth(win.width * 0.9f, 1.0f, 0.1f);
            label->setPosition({win.width / 2, win.height / 2});
            label->setID("long-word-label");

            label->runAction(CCSequence::create(
                CCDelayTime::create(0.4f),
                CCFadeOut::create(0.3f),
                CCRemoveSelf::create(),
                nullptr
            ));

            ui->addChild(label, 1000);
        }
        return result;
    }
};
