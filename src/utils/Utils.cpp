#include <ServerAPIEvents.hpp>
#include "Utils.hpp"

std::string const& Utils::RequestUserAgent = "RateUtilities/" + Mod::get()->getVersion().toNonVString();
asp::Duration const Utils::RequestTimeout = asp::Duration::fromSecs(5);

// https://github.com/hiimjasmine00/jasmine-tools/blob/6b6a3b00536a341791eb0de33e53b63c49baa8df/src/jasmine.cpp#L39-L66
std::string Utils::GetBaseUrl() {
    if (!Loader::get()->isModLoaded("km7dev.server_api")) {
        return "";
    }

    auto url = ServerAPIEvents::getCurrentServer().url;

    // No server override is registered: use Geometry Dash's default server URL.
    if (url.empty() || url == "NONE_REGISTERED") {
        url = ServerAPIEvents::getBaseUrl();
    }

    while (url.ends_with('/')) {
        url.pop_back();
    }

    return url;
}

bool Utils::IsOnGdps() {
    const auto url = Utils::GetBaseUrl();
    return !url.empty() && url.find("://www.boomlings.com/database") == std::string::npos;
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
