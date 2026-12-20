#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/utils/file.hpp>
#include <Geode/utils/async.hpp>

using namespace geode::prelude;

class $modify(NaNPauseLayer, PauseLayer) {
	struct Fields {
		CCNode* overlay = nullptr;
	};

	void customSetup() {
		PauseLayer::customSetup();

		auto spr = ButtonSprite::create("NaN");
		auto btn = CCMenuItemSpriteExtra::create(
			spr, this, menu_selector(NaNPauseLayer::onNaN)
		);

		auto menu = CCMenu::create();
		menu->addChild(btn);

		auto winSize = CCDirector::get()->getWinSize();
		menu->setPosition({ winSize.width - 50.f, 40.f });
		this->addChild(menu);
	}

	void onNaN(CCObject*) {
		auto fields = m_fields.self();

		// toggle off
		if (fields->overlay) {
			fields->overlay->removeFromParent();
			fields->overlay = nullptr;
			return;
		}

		// no video chosen yet: ask for one
		auto path = Mod::get()->getSettingValue<std::filesystem::path>("video-path");
		if (path.empty()) {
			async::spawn(
				file::pick(file::PickMode::OpenFile, {}),
				[](auto result) {
					if (result.isOk()) {
						Mod::get()->setSettingValue<std::filesystem::path>("video-path", result.unwrap());
					}
				}
			);
			return;
		}

		// video chosen: show overlay (placeholder until playback is added)
		auto winSize = CCDirector::get()->getWinSize();
		auto overlay = CCLayerColor::create({ 0, 0, 0, 200 }, winSize.width, winSize.height);
		overlay->setZOrder(100);

		auto name = geode::utils::string::pathToString(path.filename());
		auto label = CCLabelBMFont::create(name.c_str(), "bigFont.fnt");
		label->setScale(0.6f);
		label->setPosition({ winSize.width / 2, winSize.height / 2 });
		overlay->addChild(label);

		this->addChild(overlay);
		fields->overlay = overlay;
	}
};
