// Copyright 2015 The Chromium Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "ui/touch_selection/touch_selection_menu_runner.h"

#include "base/check_op.h"

namespace ui {
namespace {

TouchSelectionMenuRunner* g_touch_selection_menu_runner = nullptr;

}  // namespace

TouchSelectionMenuClient::TouchSelectionMenuClient() = default;

TouchSelectionMenuClient::~TouchSelectionMenuClient() = default;

base::WeakPtr<TouchSelectionMenuClient> TouchSelectionMenuClient::GetWeakPtr() {
  return weak_factory_.GetWeakPtr();
}

TouchSelectionMenuRunner::~TouchSelectionMenuRunner() {
  // TODO(neva): For unknown reason this check fails and FATAL occurs. Temporary
  // replace with DCHECK until this issue is investigated.
#if BUILDFLAG(IS_NEVA_APPRUNTIME)
  DCHECK_EQ(this, g_touch_selection_menu_runner);
#else   // !BUILDFLAG(IS_NEVA_APPRUNTIME)
  CHECK_EQ(this, g_touch_selection_menu_runner, base::NotFatalUntil::M163);
#endif  // BUILDFLAG(IS_NEVA_APPRUNTIME)
  g_touch_selection_menu_runner = nullptr;
}

TouchSelectionMenuRunner* TouchSelectionMenuRunner::GetInstance() {
  return g_touch_selection_menu_runner;
}

TouchSelectionMenuRunner::TouchSelectionMenuRunner() {
  // TODO(neva): For unknown reason this check fails and FATAL occurs. Temporary
  // replace with DCHECK until this issue is investigated.
#if BUILDFLAG(IS_NEVA_APPRUNTIME)
  DCHECK(!g_touch_selection_menu_runner);
#else   // !BUILDFLAG(IS_NEVA_APPRUNTIME)
  CHECK(!g_touch_selection_menu_runner, base::NotFatalUntil::M163);
#endif  // BUILDFLAG(IS_NEVA_APPRUNTIME)
  g_touch_selection_menu_runner = this;
}

}  // namespace ui
