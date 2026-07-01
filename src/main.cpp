#include <Geode/Geode.hpp>
#include <Geode/modify/EditLevelLayer.hpp>
#include <fstream>
#include <sstream>
#include <filesystem>

using namespace geode::prelude;

class $modify(MyEditLevelLayer, EditLevelLayer) {
    bool init(GJGameLevel* level) {
        if (!EditLevelLayer::init(level))
            return false;

        // Ищем правое меню на слое редактирования уровня
        auto menu = this->getChildByID("level-actions-menu"); 
        if (!menu) {
            menu = this->getChildByID("editor-ui-right-menu");
        }

        if (!menu)
            return true;

        // --- КНОПКА EXPORT ---
        auto expSprite = ButtonSprite::create("Export", "goldFont.fnt", "GJ_button_01.png", .8f);
        auto expBtn = CCMenuItemSpriteExtra::create(
            expSprite,
            this,
            menu_selector(MyEditLevelLayer::onExport)
        );
        expBtn->setScale(.7f);
        expBtn->setID("export-level-button"_spr);
        menu->addChild(expBtn);

        // --- КНОПКА IMPORT ---
        auto impSprite = ButtonSprite::create("Import", "goldFont.fnt", "GJ_button_02.png", .8f); // Зеленая кнопка
        auto impBtn = CCMenuItemSpriteExtra::create(
            impSprite,
            this,
            menu_selector(MyEditLevelLayer::onImport)
        );
        impBtn->setScale(.7f);
        impBtn->setID("import-level-button"_spr);
        menu->addChild(impBtn);

        // Обновляем разметку меню
        menu->updateLayout();

        return true;
    }

    void onExport(CCObject*) {
        if (!m_level) {
            FLAlertLayer::create("Error", "No level data found", "OK")->show();
            return;
        }

        std::string levelData = m_level->m_levelString;

        if (levelData.empty()) {
            FLAlertLayer::create("Error", "Level data is empty. Try opening it in the editor first.", "OK")->show();
            return;
        }

        std::string filename = "export.gmd";
        auto gameDir = std::filesystem::current_path();
        auto fullPath = gameDir / filename;

        std::ofstream out(fullPath);
        if (!out.is_open()) {
            FLAlertLayer::create("Error", "Couldn't create file in game directory", "OK")->show();
            return;
        }

        out << levelData;
        out.close();

        std::string message = "Export successfully!\nPath: " + fullPath.string();
        FLAlertLayer::create("Export", message, "Ok")->show();
    }

    void onImport(CCObject*) {
        if (!m_level) {
            FLAlertLayer::create("Error", "No level selected to import into", "OK")->show();
            return;
        }

        std::string filename = "export.gmd";
        auto gameDir = std::filesystem::current_path();
        auto fullPath = gameDir / filename;

        // Проверяем, существует ли файл через стандартный std::filesystem
        if (!std::filesystem::exists(fullPath)) {
            FLAlertLayer::create("Error", "export.gmd not found in game directory!", "OK")->show();
            return;
        }

        // Читаем данные из файла
        std::ifstream in(fullPath);
        if (!in.is_open()) {
            FLAlertLayer::create("Error", "Couldn't open export.gmd", "OK")->show();
            return;
        }

        std::stringstream buffer;
        buffer << in.rdbuf();
        std::string levelData = buffer.str();
        in.close();

        if (levelData.empty()) {
            FLAlertLayer::create("Error", "File is empty!", "OK")->show();
            return;
        }

        // Записываем данные в текущий уровень
        m_level->m_levelString = levelData;

        // Показываем окно об успешном импорте (убрали неработающий метод обновления UI)
        FLAlertLayer::create("Import", "Import successfully!\nLevel data has been overwritten.", "Ok")->show();
    }
};