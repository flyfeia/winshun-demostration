#include "winshun.h"

#include <string>
#include <utility>

class Demonstration final : public winshun::Plugin {
protected:
    std::string name() const override
    {
        return "ll.demostration";
    }

    winshun::Items query(const winshun::Query&) override
    {
        const std::string itemTitle = localized("桌面演示", "Desktop presentation");
        const std::string itemSubtitle = localized(
            "在实时的桌面上画框、箭头和文字；按 Enter 开始或退出",
            "Draw shapes, arrows and text over the live desktop; Enter starts or exits");
        const std::string actionTitle = localized(
            "开始或退出桌面演示",
            "Start or exit desktop presentation");

        winshun::Item item("start", itemTitle, itemSubtitle);
        item.withIcon("glyph:U+E70F")
            .withScore(100)
            .withCopy(itemTitle)
            .favoritable()
            .withActions({winshun::Action{"toggle", actionTitle, "Enter"}});
        return {std::move(item)};
    }

    winshun::Effects action(const winshun::ActionRequest& request) override
    {
        const std::string itemId =
            request.item.isObject() && request.item["id"].isString()
                ? request.item["id"].toString()
                : std::string();
        if (itemId != "start")
            return {winshun::effect::keep()};

        const winshun::Json result =
            tool("screenshot", winshun::Json::Object{{"item", "present"}});

        if (result.isObject() && result.has("error")) {
            std::string reason;
            const winshun::Json& error = result["error"];
            if (error.isObject() && error["message"].isString())
                reason = error["message"].toString();
            if (reason.empty())
                reason = localized("未知错误", "unknown error");
            return {
                winshun::effect::notify(
                    localized("无法启动桌面演示：", "Could not start desktop presentation: ") + reason),
                winshun::effect::hide()};
        }

        std::string state;
        if (result.isObject() && result["state"].isString())
            state = result["state"].toString();

        if (state == "ok")
            return {winshun::effect::hide()};

        if (state == "missing") {
            return {
                winshun::effect::notify(localized(
                    "需要先安装并启用“截图与录屏”插件",
                    "Install and enable the Screenshot and recording plugin first")),
                winshun::effect::hide()};
        }

        if (state == "off") {
            return {
                winshun::effect::notify(localized(
                    "请先启用“截图与录屏”插件，再重新开始桌面演示",
                    "Enable the Screenshot and recording plugin, then start the desktop presentation again")),
                winshun::effect::hide()};
        }

        return {
            winshun::effect::notify(localized(
                "截图插件没有返回有效的启动状态",
                "The screenshot plugin did not return a valid start state")),
            winshun::effect::hide()};
    }

private:
    std::string localized(const char* chinese, const char* english) const
    {
        return this->chinese() ? chinese : english;
    }
};

int main()
{
    return Demonstration().serve();
}
