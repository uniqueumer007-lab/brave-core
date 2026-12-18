/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef BRAVE_BROWSER_UI_WEBUI_BRAVE_WALLET_WALLET_CROSS_SITE_TEST_BASE_H_
#define BRAVE_BROWSER_UI_WEBUI_BRAVE_WALLET_WALLET_CROSS_SITE_TEST_BASE_H_

#include <string>

#include "base/functional/callback.h"
#include "base/synchronization/lock.h"
#include "base/thread_annotations.h"
#include "chrome/test/base/in_process_browser_test.h"
#include "net/test/embedded_test_server/embedded_test_server.h"
#include "net/test/embedded_test_server/http_request.h"
#include "url/gurl.h"

namespace content {
class WebContents;
}  // namespace content

namespace brave_wallet {

// Shared fixture for SameSite cookie / Sec-Fetch-Site checks when the wallet
// opens an https explorer URL. Subclasses get a Strict+Lax cookie setup and
// helpers to open a URL and read the /echoheader response.
class WalletCrossSiteTestBase : public InProcessBrowserTest {
 public:
  WalletCrossSiteTestBase();
  ~WalletCrossSiteTestBase() override;

  void SetUpOnMainThread() override;

  content::WebContents* active_contents();

  // Runs `open`, which must open `url` in a new tab, and returns the echoed
  // Cookie header body of that tab.
  std::string OpenAndReadEcho(base::OnceClosure open, const GURL& url);

  // Returns `name` from the last explorer request seen by the server.
  std::string ExplorerRequestHeader(const std::string& name);

 protected:
  void MonitorRequest(const net::test_server::HttpRequest& request);

  static constexpr char kExplorerHost[] = "a.test";
  static constexpr char kEchoPath[] = "/echoheader?Cookie";

  net::EmbeddedTestServer https_server_{net::EmbeddedTestServer::TYPE_HTTPS};
  GURL explorer_url_;

  base::Lock lock_;
  net::test_server::HttpRequest::HeaderMap explorer_headers_
      GUARDED_BY(lock_);
};

}  // namespace brave_wallet

#endif  // BRAVE_BROWSER_UI_WEBUI_BRAVE_WALLET_WALLET_CROSS_SITE_TEST_BASE_H_
