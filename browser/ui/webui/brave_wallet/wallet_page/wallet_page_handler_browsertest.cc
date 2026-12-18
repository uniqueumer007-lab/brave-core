/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "brave/browser/ui/webui/brave_wallet/wallet_page/wallet_page_handler.h"

#include <string>

#include "base/functional/bind.h"
#include "brave/browser/ui/webui/brave_wallet/wallet_cross_site_test_base.h"
#include "brave/components/brave_wallet/common/brave_wallet.mojom.h"
#include "brave/components/brave_wallet/common/web_ui_constants.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/tabs/tab_strip_model.h"
#include "chrome/test/base/ui_test_utils.h"
#include "content/public/browser/navigation_controller.h"
#include "content/public/browser/navigation_entry.h"
#include "content/public/browser/web_contents.h"
#include "content/public/browser/web_ui.h"
#include "content/public/test/browser_test.h"
#include "mojo/public/cpp/bindings/remote.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "url/gurl.h"

namespace brave_wallet {

class WalletPageHandlerBrowserTest : public WalletCrossSiteTestBase {};

// The mojom entry point used by the full-page wallet.
IN_PROC_BROWSER_TEST_F(WalletPageHandlerBrowserTest,
                       OpenCrossSiteUrl_WithholdsStrictCookies) {
  ASSERT_TRUE(
      ui_test_utils::NavigateToURL(browser(), GURL(kBraveUIWalletPageURL)));
  content::WebContents* wallet = active_contents();
  ASSERT_TRUE(wallet->GetWebUI());
  const int tab_count = browser()->tab_strip_model()->count();

  mojo::Remote<mojom::PageHandler> remote;
  WalletPageHandler handler(remote.BindNewPipeAndPassReceiver(),
                            browser()->GetProfile(),
                            *wallet->GetWebUI()->GetController());

  const std::string echo =
      OpenAndReadEcho(base::BindOnce(&WalletPageHandler::OpenCrossSiteUrl,
                                     base::Unretained(&handler), explorer_url_),
                      explorer_url_);
  EXPECT_EQ(echo.find("strict=1"), std::string::npos) << echo;
  EXPECT_NE(echo.find("lax=1"), std::string::npos) << echo;
  EXPECT_EQ("cross-site", ExplorerRequestHeader("Sec-Fetch-Site"));
  EXPECT_EQ(tab_count + 1, browser()->tab_strip_model()->count());

  content::NavigationEntry* entry =
      active_contents()->GetController().GetLastCommittedEntry();
  ASSERT_TRUE(entry);
  EXPECT_TRUE(entry->GetReferrer().url.is_empty());
}

// Only http(s) is accepted; the WebUI must not open privileged or script URLs.
IN_PROC_BROWSER_TEST_F(WalletPageHandlerBrowserTest,
                       OpenCrossSiteUrl_RejectsNonHttpUrls) {
  ASSERT_TRUE(
      ui_test_utils::NavigateToURL(browser(), GURL(kBraveUIWalletPageURL)));
  content::WebContents* wallet = active_contents();
  ASSERT_TRUE(wallet->GetWebUI());
  const int tab_count = browser()->tab_strip_model()->count();

  mojo::Remote<mojom::PageHandler> remote;
  WalletPageHandler handler(remote.BindNewPipeAndPassReceiver(),
                            browser()->GetProfile(),
                            *wallet->GetWebUI()->GetController());

  for (const char* spec :
       {"javascript:alert(1)", "chrome://settings/", "file:///etc/passwd",
        "data:text/html,hi", "about:blank", "not a url"}) {
    handler.OpenCrossSiteUrl(GURL(spec));
  }
  EXPECT_EQ(tab_count, browser()->tab_strip_model()->count());
}

}  // namespace brave_wallet
