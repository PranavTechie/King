#pragma once
#include <string>
#include "network.h"

bool do_auth(Network& net, const std::string& secret, std::string& agent_id, const std::string& hostname);
