/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "brave/browser/ui/webui/toolkit/toolkit_ui.h"

#include <array>

#include "brave/browser/ui/webui/brave_webui_source.h"
#include "components/grit/brave_components_resources.h"
#include "content/public/browser/web_ui.h"
#include "ui/webui/resource_path.h"

namespace {

constexpr auto kToolkitResources = std::to_array<webui::ResourcePath>({
    {"toolkit.js", IDR_TOOLKIT_JS},
    {"toolkit.css", IDR_TOOLKIT_CSS},
    {"claims.html", IDR_TOOLKIT_CLAIMS_HTML},
    {"claims.js", IDR_TOOLKIT_CLAIMS_JS},
});

}  // namespace

ToolkitUI::ToolkitUI(content::WebUI* web_ui)
    : content::WebUIController(web_ui) {
  CreateAndAddWebUIDataSource(web_ui, kToolkitHost, kToolkitResources,
                              IDR_TOOLKIT_HTML);
}

ToolkitUI::~ToolkitUI() = default;

WEB_UI_CONTROLLER_TYPE_IMPL(ToolkitUI)
