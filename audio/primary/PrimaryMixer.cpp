/*
 * Copyright (C) 2023 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#define LOG_TAG "AHAL_PrimaryMixer"

#include <iostream>
#include <fstream>

#include <android-base/logging.h>
#include <cutils/properties.h>

#include "PrimaryMixer.h"

namespace aidl::android::hardware::audio::core::primary {

PrimaryMixer::PrimaryMixer() :
    alsa::Mixer(getDefaultCardPrefix()),
    mAlsaCard(getCardIdFromNamePrefix(getDefaultCardPrefix())) {}

const std::string PrimaryMixer::getDefaultCardPrefix() {
    // 1. Property takes precedence on everything
    // 2. If property not found, we can hard-code based on compatible
    std::string defaultPrefix;
    std::ifstream procfile("/proc/device-tree/compatible", std::ios::binary);
    if (!procfile.is_open()) {
        defaultPrefix = kDefaultAlsaCardNamePrefix;
    }

    std::string compatible;
    if (!getline(procfile, compatible, '\0')) {
        defaultPrefix = kDefaultAlsaCardNamePrefix;
    }

    if (compatible == std::string("beagle,am625-beagleplay")) {
        defaultPrefix = kDefaultBeagleAlsaCardNamePrefix;
    } else if (compatible.find("ti,j722s") != std::string::npos) {
      defaultPrefix = "J722SEVM";
    } else {
      defaultPrefix = kDefaultAlsaCardNamePrefix;
    }

    char card_prefix[PROPERTY_VALUE_MAX];
    property_get("vendor.ti.audio.cardprefix",
                 card_prefix,
                 defaultPrefix.c_str());

    return std::string(card_prefix);
}

// static
PrimaryMixer& PrimaryMixer::getInstance() {
    static PrimaryMixer gInstance;
    return gInstance;
}

}  // namespace aidl::android::hardware::audio::core::primary
