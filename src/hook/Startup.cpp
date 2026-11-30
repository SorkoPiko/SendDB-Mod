#include <Geode/loader/ModEvent.hpp>
#include <node/ShaderNode.hpp>
#include <utils/TimeUtils.hpp>
// optional dependency, the header is only there when a compatible version is on the index
#if __has_include(<camila314.geode-uri/GeodeURI.hpp>)
#include <camila314.geode-uri/GeodeURI.hpp>
#define SENDDB_HAS_GEODE_URI
#endif
#include <layer/LeaderboardLayer.hpp>
#include <manager/SendDBIntegration.hpp>

$on_mod(Loaded) {
    ShaderNode::firstTime = TimeUtils::getCurrentTimestamp();
#ifdef SENDDB_HAS_GEODE_URI
    handleURI("senddb", [](std::string const& path) {
        // soon 👀
    }).leak();
#endif

    listenForSettingChanges<int>("cacheTime", [](const int value) {
        SendDBIntegration::get()->getCache().setCacheDuration(value * 60);
    });

    listenForSettingChanges<int>("leaderboardPerPage", [](const int value) {
        LeaderboardLayer::query.limit = value;
        LeaderboardLayer::query.offset = 0;
    });
}