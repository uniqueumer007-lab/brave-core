/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef BRAVE_BROWSER_UI_WEBUI_TOOLKIT_TOOLKIT_UI_H_
#define BRAVE_BROWSER_UI_WEBUI_TOOLKIT_TOOLKIT_UI_H_

#include "brave/components/constants/webui_url_constants.h"
#include "content/public/browser/web_ui_controller.h"
#include "content/public/browser/webui_config.h"
#include "content/public/common/url_constants.h"

class ToolkitUI;

class ToolkitUIConfig : public content::DefaultWebUIConfig<ToolkitUI> {
 public:
  ToolkitUIConfig()
      : DefaultWebUIConfig(content::kChromeUIScheme, kToolkitHost) {}
};

class ToolkitUI : public content::WebUIController {
 public:
  explicit ToolkitUI(content::WebUI* web_ui);

  ToolkitUI(const ToolkitUI&) = delete;
  ToolkitUI& operator=(const ToolkitUI&) = delete;

  ~ToolkitUI() override;

  WEB_UI_CONTROLLER_TYPE_DECL();
};

#endif  // BRAVE_BROWSER_UI_WEBUI_TOOLKIT_TOOLKIT_UI_H_
