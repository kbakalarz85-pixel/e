#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/SimplePlayer.hpp>

using namespace geode::prelude;

static constexpr int HAT_TAG = 0x5A27A;

static CCSprite* makeHat(float targetWidth) {
	auto hat = CCSprite::create(Mod::get()->expandSpriteName("santa_hat.png").data());
	if (!hat) return nullptr;
	// niezależnie od rozdzielczości PNG czapka ma stały rozmiar względem ikony
	hat->setScale(targetWidth / hat->getContentSize().width);
	hat->setTag(HAT_TAG);
	hat->setZOrder(100);
	return hat;
}

// ---------- Ikona gracza w poziomie ----------
class $modify(SantaPlayer, PlayerObject) {
	bool init(int player, int ship, GJBaseGameLayer* gameLayer, CCLayer* layer, bool playLayer) {
		if (!PlayerObject::init(player, ship, gameLayer, layer, playLayer)) return false;

		if (!Mod::get()->getSettingValue<bool>("show-in-game")) return true;
		if (!m_iconSprite) return true;

		float scale = static_cast<float>(Mod::get()->getSettingValue<double>("hat-scale"));
		auto size = m_iconSprite->getContentSize();

		if (auto hat = makeHat(size.width * 0.95f * scale)) {
			hat->setAnchorPoint({0.5f, 0.2f});
			hat->setPosition({size.width / 2.f + 3.f, size.height - 4.f});
			hat->setRotation(12.f);
			m_iconSprite->addChild(hat);
		}
		return true;
	}
};

// ---------- Ikony w menu / garażu / profilach ----------
class $modify(SantaSimplePlayer, SimplePlayer) {
	bool init(int iconID) {
		if (!SimplePlayer::init(iconID)) return false;

		if (!Mod::get()->getSettingValue<bool>("show-in-menus")) return true;

		float scale = static_cast<float>(Mod::get()->getSettingValue<double>("hat-scale"));
		if (auto hat = makeHat(30.f * scale)) {
			hat->setAnchorPoint({0.5f, 0.2f});
			hat->setPosition({4.f, 12.f});
			hat->setRotation(12.f);
			this->addChild(hat);
		}
		return true;
	}
};
