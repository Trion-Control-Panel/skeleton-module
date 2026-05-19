# ArgusCore Skeleton Module

Starter template for building modules for **ArgusCore** (TrinityCore Legion 7.3.5 fork).

---

## What is a module?

A module is a standalone C++ library that compiles alongside ArgusCore and hooks into the server without touching the core source. Modules live outside ArgusCore's repository and are linked in at build time via `ARGUS_EXTRA_MODULE_DIRS`.

---

## File structure

```
mod-myfeature/
├── CMakeLists.txt          required — tells CMake how to build the module
├── README.md               this file
├── LICENSE
├── conf/
│   └── my_custom.conf.dist  config keys — copy to your server's config folder
├── data/
│   └── sql/
│       ├── db-auth/         optional SQL migrations for the auth database
│       ├── db-characters/   optional SQL migrations for the characters database
│       └── db-world/        optional SQL migrations for the world database
└── src/
    └── mod_myfeature.cpp   all your script classes + entry point function
```

---

## How to create a new module

### 1. Copy this repo

```
cp -r skeleton-module mod-myfeature
```

### 2. Edit `CMakeLists.txt`

Change the `NAME` to PascalCase. This name drives everything:

```cmake
add_argus_module(NAME "MyFeature")
```

### 3. Rename and edit the source file

Rename `src/mod_skeleton.cpp` to `src/mod_myfeature.cpp`. Inside it:

- Rename the script classes to reflect your feature
- Change the hook lists to only the hooks you implement (see below)
- Rename the entry point to match: `void AddMyFeatureScripts()`

### 4. Build with ArgusCore

Pass your module's path to CMake:

```
cmake -DARGUS_EXTRA_MODULE_DIRS="C:/path/to/mod-myfeature" C:/path/to/ArgusCore
```

Multiple modules:

```
cmake -DARGUS_EXTRA_MODULE_DIRS="C:/path/mod-a;C:/path/mod-b" C:/path/to/ArgusCore
```

ArgusCore generates the loader automatically — there is no loader file to write or maintain.

---

## Hook system

ArgusCore uses an opt-in hook system. Declare only the hooks your class actually implements. The dispatcher skips your class entirely for every other event — no empty virtual calls.

### WorldScript hooks

```cpp
class MyWorldScript : public WorldScript
{
public:
    MyWorldScript() : WorldScript("MyWorldScript", {
        WORLDHOOK_ON_CONFIG_LOAD,   // called on server start and /reload config
    }) { }

    void OnConfigLoad(bool reload) override { }
};
```

| Enum value | When it fires |
|---|---|
| `WORLDHOOK_ON_OPEN_STATE_CHANGE` | World opens or closes |
| `WORLDHOOK_ON_CONFIG_LOAD` | Config loaded / `/reload config` |
| `WORLDHOOK_ON_MOTD_CHANGE` | Message of the day changed |
| `WORLDHOOK_ON_SHUTDOWN_INITIATE` | Shutdown countdown started |
| `WORLDHOOK_ON_SHUTDOWN_CANCEL` | Shutdown cancelled |
| `WORLDHOOK_ON_UPDATE` | Every world tick (keep it fast) |
| `WORLDHOOK_ON_STARTUP` | Server fully started |
| `WORLDHOOK_ON_SHUTDOWN` | Server shutting down |

### PlayerScript hooks

```cpp
class MyPlayer : public PlayerScript
{
public:
    MyPlayer() : PlayerScript("MyPlayer", {
        PLAYERHOOK_ON_LOGIN,
        PLAYERHOOK_ON_MAP_CHANGED,
    }) { }

    void OnLogin(Player* player, bool firstLogin) override { }
    void OnMapChanged(Player* player) override { }
};
```

| Enum value | Method signature |
|---|---|
| `PLAYERHOOK_ON_LOGIN` | `OnLogin(Player*, bool firstLogin)` |
| `PLAYERHOOK_ON_LOGOUT` | `OnLogout(Player*)` |
| `PLAYERHOOK_ON_CREATE` | `OnCreate(Player*)` |
| `PLAYERHOOK_ON_DELETE` | `OnDelete(ObjectGuid, uint32 accountId)` |
| `PLAYERHOOK_ON_SAVE` | `OnSave(Player*)` |
| `PLAYERHOOK_ON_MAP_CHANGED` | `OnMapChanged(Player*)` |
| `PLAYERHOOK_ON_LEVEL_CHANGED` | `OnLevelChanged(Player*, uint8 oldLevel)` |
| `PLAYERHOOK_ON_GIVE_XP` | `OnGiveXP(Player*, uint32& amount, Unit* victim)` |
| `PLAYERHOOK_ON_UPDATE_ZONE` | `OnUpdateZone(Player*, uint32 newZone, uint32 newArea)` |
| `PLAYERHOOK_ON_BIND_TO_INSTANCE` | `OnBindToInstance(Player*, Difficulty, uint32 mapId, bool permanent, uint8 extendState)` |
| `PLAYERHOOK_ON_PVP_KILL` | `OnPVPKill(Player* killer, Player* killed)` |
| `PLAYERHOOK_ON_CREATURE_KILL` | `OnCreatureKill(Player* killer, Creature* killed)` |
| `PLAYERHOOK_ON_PLAYER_KILLED_BY_CREATURE` | `OnPlayerKilledByCreature(Creature* killer, Player* killed)` |
| `PLAYERHOOK_ON_SPELL_CAST` | `OnSpellCast(Player*, Spell*, bool skipCheck)` |
| `PLAYERHOOK_ON_CHAT` | `OnChat(Player*, uint32 type, uint32 lang, std::string& msg)` |
| `PLAYERHOOK_ON_DUEL_REQUEST` | `OnDuelRequest(Player* target, Player* challenger)` |
| `PLAYERHOOK_ON_DUEL_START` | `OnDuelStart(Player*, Player*)` |
| `PLAYERHOOK_ON_DUEL_END` | `OnDuelEnd(Player* winner, Player* loser, DuelCompleteType)` |
| `PLAYERHOOK_ON_MONEY_CHANGED` | `OnMoneyChanged(Player*, int64& amount)` |
| `PLAYERHOOK_ON_REPUTATION_CHANGE` | `OnReputationChange(Player*, uint32 factionId, int32& standing, bool incremental)` |
| `PLAYERHOOK_ON_QUEST_STATUS_CHANGE` | `OnQuestStatusChange(Player*, uint32 questId)` |
| `PLAYERHOOK_ON_PLAYER_REPOP` | `OnPlayerRepop(Player*)` |
| `PLAYERHOOK_ON_MOVIE_COMPLETE` | `OnMovieComplete(Player*, uint32 movieId)` |

---

## Config API

Read config values in `OnConfigLoad`:

```cpp
sConfigMgr->GetBoolDefault("MyModule.Enable", true)
sConfigMgr->GetIntDefault("MyModule.SomeInt", 10)
sConfigMgr->GetFloatDefault("MyModule.SomeFloat", 1.0f)
sConfigMgr->GetStringDefault("MyModule.SomeString", "default")
```

Store them in `static` globals so they are read-only during gameplay. Config is re-read automatically on `/reload config`.

---

## Naming convention

| CMakeLists.txt `NAME` | Entry point function | Target library |
|---|---|---|
| `"Skeleton"` | `void AddSkeletonScripts()` | `mod-skeleton` |
| `"MyFeature"` | `void AddMyFeatureScripts()` | `mod-myfeature` |
| `"SoloCraft"` | `void AddSoloCraftScripts()` | `mod-solocraft` |
