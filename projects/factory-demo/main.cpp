// SPDX-License-Identifier: MIT
#include "eh_agent.h"

extern "C" void vameter_factory_main();

extern "C" void app_main()
{
    ESP_ERROR_CHECK(eh_agent_start());
    ESP_ERROR_CHECK(eh_manage_wifi());
    vameter_factory_main();
}
