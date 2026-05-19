/*
 * This file is part of the ArgusCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Skeleton module — starter template for ArgusCore modules.
 *
 * Rename this file, rename the classes, change the hook list and config key,
 * then implement your logic. See README.md for a full walkthrough.
 *
 * Config: my_custom.conf.dist
 */

#include "Chat.h"
#include "Config.h"
#include "Player.h"
#include "ScriptMgr.h"

// ---------------------------------------------------------------------------
// Config globals — written once in OnConfigLoad, read-only during gameplay.
// ---------------------------------------------------------------------------

static bool cfg_Enable = true;

// ---------------------------------------------------------------------------
// Config loader — declare only WORLDHOOK_ON_CONFIG_LOAD so this class is
// called only when the config is loaded/reloaded and not on every other
// WorldScript event.
// ---------------------------------------------------------------------------

class MyWorldScript : public WorldScript
{
public:
    MyWorldScript() : WorldScript("MyWorldScript", { WORLDHOOK_ON_CONFIG_LOAD }) { }

    void OnConfigLoad(bool /*reload*/) override
    {
        cfg_Enable = sConfigMgr->GetBoolDefault("MyModule.Enable", true);
    }
};

// ---------------------------------------------------------------------------
// Player hook — declare only the hooks you actually implement.
// The dispatcher skips this class entirely for every other player event.
// ---------------------------------------------------------------------------

class MyPlayer : public PlayerScript
{
public:
    MyPlayer() : PlayerScript("MyPlayer", { PLAYERHOOK_ON_LOGIN }) { }

    void OnLogin(Player* player, bool /*firstLogin*/) override
    {
        if (cfg_Enable)
            ChatHandler(player->GetSession()).SendSysMessage("Hello World from my module!");
    }
};

// ---------------------------------------------------------------------------
// Entry point — name must match add_argus_module(NAME "Skeleton") in
// CMakeLists.txt: void Add<NAME>Scripts().
// ---------------------------------------------------------------------------

void AddSkeletonScripts()
{
    new MyWorldScript();
    new MyPlayer();
}
