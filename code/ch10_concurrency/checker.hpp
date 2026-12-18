#pragma once

#include <functional>
#include <map>
#include <string>
#include <vector>

// The checker is called from many threads at once, so it must be safe to call concurrently.
using UrlChecker = std::function<bool(const std::string&)>;

// Checks every URL concurrently; returns url -> reachable.
std::map<std::string, bool> check_websites(const UrlChecker& check,
                                           const std::vector<std::string>& urls);
