#include <Geode/modify/MusicDownloadManager.hpp>

using namespace geode::prelude;

class $modify(MyMusicDownloadManager, MusicDownloadManager) {
	bool isSFXDownloaded(int id) {
		if (!Mod::get()->getSettingValue<bool>("enabled")) return MusicDownloadManager::isSFXDownloaded(id);
		if (LevelEditorLayer::get() && !Mod::get()->getSettingValue<bool>("preventDownloadsInLevelEditor")) {
			return MusicDownloadManager::isSFXDownloaded(id);
		}
		if (CCScene::get() && CCScene::get()->getChildByType<LevelInfoLayer>(0) && CCScene::get()->getChildByType<LevelInfoLayer>(0)->m_level) {
			GJGameLevel* level = CCScene::get()->getChildByType<LevelInfoLayer>(0)->m_level;
			if (level && level->isPlatformer() && !Mod::get()->getSettingValue<bool>("preventDownloadsForPlatformerLevels")) {
				return MusicDownloadManager::isSFXDownloaded(id);
			}
			if (level && !level->isPlatformer() && !Mod::get()->getSettingValue<bool>("preventDownloadsForClassicLevels")) {
				return MusicDownloadManager::isSFXDownloaded(id);
			}
		}
		return true;
	}
};