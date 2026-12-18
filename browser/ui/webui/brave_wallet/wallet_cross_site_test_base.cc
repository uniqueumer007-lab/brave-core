/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "brave/browser/ui/webui/brave_wallet/wallet_cross_site_test_base.h"

#include <utility>

#include "base/containers/map_util.h"
#include "base/functional/bind.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/tabs/tab_strip_model.h"
#include "chrome/test/base/ui_test_utils.h"
#include "content/public/browser/web_contents.h"
#include "content/public/test/browser_test_utils.h"
#include "net/dns/mock_host_resolver.h"
#include "net/test/embedded_test_server/default_handlers.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace brave_wallet {

WalletCrossSiteTestBase::WalletCrossSiteTestBase() = default;
WalletCrossSiteTestBase::~WalletCrossSiteTestBase() = default;

void WalletCrossSiteTestBase::SetUpOnMainThread() {
  InProcessBrowserTest::SetUpOnMainThread();
  host_resolver()->AddRule("*", "127.0.0.1");
  https_server_.SetCertHostnames({kExplorerHost});
  net::test_server::RegisterDefaultHandlers(&https_server_);
  https_server_.RegisterRequestMonitor(base::BindRepeating(
      &WalletCrossSiteTestBase::MonitorRequest, base::Unretained(this)));
  ASSERT_TRUE(https_server_.Start());

  explorer_url_ = https_server_.GetURL(kExplorerHost, kEchoPath);
  ASSERT_TRUE(content::SetCookie(browser()->GetProfile(), explorer_url_,
                                 "strict=1; SameSite=Strict; Secure"));
  ASSERT_TRUE(content::SetCookie(browser()->GetProfile(), explorer_url_,
                                 "lax=1; SameSite=Lax; Secure"));
}

content::WebContents* WalletCrossSiteTestBase::active_contents() {
  return browser()->tab_strip_model()->GetActiveWebContents();
}

std::string WalletCrossSiteTestBase::OpenAndReadEcho(base::OnceClosure open,
                                                     const GURL& url) {
  ui_test_utils::TabAddedWaiter tab_added(browser());
  std::move(open).Run();
  content::WebContents* new_tab = tab_added.Wait();
  EXPECT_TRUE(content::WaitForLoadStop(new_tab));
  EXPECT_EQ(new_tab, active_contents());
  EXPECT_EQ(url, new_tab->GetLastCommittedURL());
  return content::EvalJs(new_tab, "document.body.innerText").ExtractString();
}

std::string WalletCrossSiteTestBase::ExplorerRequestHeader(
    const std::string& name) {
  base::AutoLock lock(lock_);
  const std::string* value = base::FindOrNull(explorer_headers_, name);
  return value ? *value : std::string();
}

void WalletCrossSiteTestBase::MonitorRequest(
    const net::test_server::HttpRequest& request) {
  if (request.relative_url != kEchoPath) {
    return;
  }
  base::AutoLock lock(lock_);
  explorer_headers_ = request.headers;
}

}  // namespace brave_wallet
