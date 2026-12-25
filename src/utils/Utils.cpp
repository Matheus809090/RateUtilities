#include <km7dev.server_api/include/ServerAPIEvents.hpp>
#include "Utils.hpp"

std::string const& Utils::RequestUserAgent = "RateUtilities/" + Mod::get()->getVersion().toNonVString();
asp::Duration const Utils::RequestTimeout = asp::Duration::fromSecs(5);

// https://github.com/hiimjasmine00/jasmine-tools/blob/6b6a3b00536a341791eb0de33e53b63c49baa8df/src/jasmine.cpp#L39-L66
std::string Utils::GetBaseUrl() {
    static std::string url = [] {
        if (Loader::get()->isModLoaded("km7dev.server_api")) {
            auto url = std::move(ServerAPIEvents::getCurrentServer().url);

            if (!url.empty() && url != "NONE_REGISTERED") {
                while (url.ends_with('/')) url = url.substr(0, url.size() - 1);
                return url;
            }
        }

        // static_assert(GEODE_COMP_GD_VERSION == 22091, "Incompatible GD version for GDPS check");

        // https://github.com/Cvolton/betterinfo-geode/blob/f498ce883bbe50c55521f99ee7dd103e827b2d31/src/utils/ServerUtils.cpp#L34-L54
        /* return std::string(reinterpret_cast<const char *>(base::get() +
            GEODE_WINDOWS(0x758A88)
            GEODE_ARM_MAC(0x946e1e)
            GEODE_INTEL_MAC(0xa5c98d)
            GEODE_ANDROID64(0x11483C0)
            GEODE_ANDROID32(0xB9D75A)
            GEODE_IOS(0x7f1da1)
        ), 0, 34); */
    }();

    return url;
}

bool Utils::IsOnGdps() {
    static bool isOnGdps = Utils::GetBaseUrl().rfind("://www.boomlings.com/database") == std::string::npos;
    return isOnGdps;
}

arc::Future<Result<bool, void>> Utils::IsModerator() {
    auto req = co_await utils::web::WebRequest()
        .userAgent(Utils::RequestUserAgent)
        .timeout(Utils::RequestTimeout)
        .bodyString(GameLevelManager::sharedState()->getBasePostString())
        .get(Utils::GetBaseUrl() + "/requestUserAccess.php");

    auto body = req.string().unwrapOrDefault();

    if (!req.ok() || body.size() <= 0) {
        auto error = req.errorMessage();

        log::error(
            "Failed requesting user access: {}",
            error.size() > 0 ? error : body
        );
        co_return Err();
    }

    co_return Ok(body != "-1" ? true : false);
}
