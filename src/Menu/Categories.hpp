#pragma once

namespace Silly::Category {
    inline constexpr const char* kTop = "Main";

    inline constexpr const char* kMovement = "Movement";
    inline constexpr const char* kFlying = "Flying";
    inline constexpr const char* kSpeed = "Speed";
    inline constexpr const char* kClimbing = "Climbing";
    inline constexpr const char* kCar = "Car";
    inline constexpr const char* kAircraft = "Aircraft";

    inline constexpr const char* kTeleport = "Teleport";
    inline constexpr const char* kWaypoints = "Waypoints";
    inline constexpr const char* kPlayers = "Players";

    inline constexpr const char* kRoom = "Room";
    inline constexpr const char* kHost = "Grant Host";
    inline constexpr const char* kOnline = "Online";
    inline constexpr const char* kChecker = "Mod Checker";

    inline constexpr const char* kSelf = "Yourself";
    inline constexpr const char* kRig = "Rig";

    inline constexpr const char* kVisual = "Visual";
    inline constexpr const char* kEsp = "ESP";

    inline constexpr const char* kItems = "Items";
    inline constexpr const char* kSpawnItems = "Spawn Items";
    inline constexpr const char* kItemList = "Item List";
    inline constexpr const char* kKit = "Item Kit";
    inline constexpr const char* kBags = "Bags";
    inline constexpr const char* kEditItems = "Edit Items";
    inline constexpr const char* kAbilities = "Item Abilities";
    inline constexpr const char* kLoot = "Loot";
    inline constexpr const char* kBuilder = "Builder";
    inline constexpr const char* kGoop = "Goop Builds";
    inline constexpr const char* kPrefabs = "Prefabs";
    inline constexpr const char* kPrefabList = "Prefab List";


    inline constexpr const char* kWeapons = "Weapons";
    inline constexpr const char* kHeldWeapons = "Held Weapons";
    inline constexpr const char* kPowers = "Powers";
    inline constexpr const char* kJutsus = "Jutsus";
    inline constexpr const char* kDragonBall = "Dragon Ball";

    inline constexpr const char* kFun = "Fun";
    inline constexpr const char* kEmotes = "Emotes";
    inline constexpr const char* kPets = "Pets";
    inline constexpr const char* kSoundBoard = "Sound Board";
    inline constexpr const char* kOnlineSounds = "Online Sounds";
    inline constexpr const char* kMusic = "Music";
    inline constexpr const char* kRock = "Rock Printer";

    inline constexpr const char* kBurgerBot = "Silly Bot";

    inline constexpr const char* kWhitelist = "Whitelist";

    inline constexpr const char* kPlugins = "Plugins";

    inline constexpr const char* kExperimental = "Experimental";

    struct Place {
        const char* name;
        const char* parent;
    };

    inline constexpr Place kLayout[] = {
            {kMovement, kTop},
            {kFlying, kMovement},
            {kSpeed, kMovement},
            {kClimbing, kMovement},
            {kCar, kMovement},
            {kAircraft, kCar},
            {kTeleport, kTop},
            {kWaypoints, kTeleport},
            {kPlayers, kTeleport},
            {kSelf, kTop},
            {kRig, kSelf},
            {kVisual, kTop},
            {kEsp, kVisual},
            {kItems, kTop},
            {kSpawnItems, kItems},
            {kItemList, kSpawnItems},
            {kKit, kItems},
            {kBags, kItems},
            {kEditItems, kItems},
            {kAbilities, kItems},
            {kLoot, kItems},
            {kBuilder, kItems},
            {kGoop, kItems},
            {kPrefabs, kItems},
            {kPrefabList, kPrefabs},
            {kWeapons, kTop},
            {kHeldWeapons, kWeapons},
            {kPowers, kWeapons},
            {kJutsus, kWeapons},
            {kDragonBall, kWeapons},
            {kFun, kTop},
            {kEmotes, kFun},
            {kPets, kFun},
            {kSoundBoard, kFun},
            {kOnlineSounds, kSoundBoard},
            {kMusic, kFun},
            {kRock, kFun},
            {kRoom, kTop},
            {kHost, kRoom},
            {kBurgerBot, kTop},
            {kWhitelist, kTop},
            {kOnline, kTop},
            {kChecker, kOnline},
            {kPlugins, kTop},
            {kExperimental, kTop},
    };

    inline constexpr const char* kOrder[] = {
            "Stick Walk", "Jump Button", "Glider", "Hover", "Soft Landing", "Web Shooters", "Noclip", "Gravity Modifier",
            "Joystick Fly", "Head Fly", "Velo Fly", "Iron Man", "Up & Down", "Fly Towards Gun",
            "Speed Boost", "Grip Speed Boost", "No Item Weight", "Dash", "Pull Mod", "Slow Time", "Time Changer",
            "Climb Anywhere", "Platforms", "Frozone", "Spider Walk", "Wall Assist", "No Slip",
            "Car Mode",
            "Teleport Gun", "Ender Pearl", "Home Trip", "Go Back", "Rewind", "Unstuck", "Void Rescue",
            "Show Waypoints", "Menu User Markers", "Mod Checker",
            "Join Menu Code", "Join Random Room", "Go To Last Room", "Leave Room", "Lock Room", "Titanic Concert", "Travis Concert", "Stickman Fight", "Silly Lore", "Battle Royale", "Sit Out",
            "RPC Blocker", "Size Changer", "Voice Changer", "Clean Mic", "Long Arms", "Quick Wheel", "Punch Mod", "Give Self Money",
            "Ghost Monkey", "Invisible", "Rig Gun", "Grab Rig", "Fake Lag", "Spin Bot", "Head Trick", "No Monster Grab",
            "Night Vision", "Head Lamp", "Wrist Info", "Performance Mode",
            "Radar", "Player Names", "Player Boxes", "Player Tracers", "Loot Names", "Monster Names", "Breadcrumb Trail",
            "Item Lock", "Grab Anywhere", "Recall Item", "Bring My Items", "Item Finder",
            "Spawn Item", "Item Gun", "Item Launcher", "Picked Item Batch", "Item Rain",
            "Random Item", "Random Item Gun", "Random Item Launcher", "Random Item Batch",
            "Giveaway Bags", "Money Bags", "Bags In Bags",
            "Water Shapes", "Get Super Soaker", "Water Stream", "Rain", "Flood", "Red And Blue", "Item Black Hole",
            "Resize Held Item", "Color Held Item", "Randomize Held Item", "Reset Held Item", "Duplicate Held Item",
            "Stick Item Editor", "Rainbow Held Item",
            "Resize Spawned Items", "Color Spawned Items", "Randomize Spawned Items", "Randomize My Items",
            "Loot Gun", "Gather Loot", "Send Nearby Loot", "Auto Send Loot",
            "Builder Mode", "Undo Block", "Clear Build", "Save Build", "Load Build",
            "Spawn Goop Build",
            "Spawn Prefab", "Prefab Gun", "Prefab Delete Gun", "Delete Last Prefab", "Delete All Prefabs", "Unblock Crashed Spawns",
"Projectile Gun", "Spawn Projectiles", "Endless Revolver", "Endless Flare Gun", "Arena Guns", "Get Arena Guns",
            "Infinite Ammo", "Rapid Fire", "No Gun Cooldown", "No Shotgun Cooldown", "No Recoil", "No Laser Overheat", "Infinite Laser Range",
            "Air Strike", "Tracking Missiles", "Hollow Purple", "Item Domain",
            "Rasengan", "Rasenshuriken", "Chidori", "Fireball Jutsu", "Water Dragon", "Shadow Clones", "Substitution", "Almighty Push", "Susanoo", "Planetary Devastation",
            "Super Saiyan", "Kamehameha", "Ki Blasts", "Spirit Bomb", "Destructo Disc", "Instant Transmission",
            "Item Wings", "Hand Effects", "Effect Gun", "Sound Button", "Laser Pointer",
            "Emote Wheel", "Stop Emote", "Emote Sounds", "Show Any Pet",
            "Play Theremin", "Play Ukulele", "Song Player",
            "Rock Printer", "Undo Print",
            "Silly Bot", "Voice Control", "Test Voice",
            "Powers Hurt Players", "Unlock All Cosmetics", "Delete Items Gun", "Steal Item Gun", "Launch Gun", "Menu User App Quit Gun", "Item Protection", "Anti Mute", "Anti Voice Chat Ban", "Join Random Menu User",
            "Owner Pick Target", "Owner Turn Mod On", "Owner Turn Mod Off", "Owner Grant Beta Tester", "Owner Grant Event Host", "Owner Grant Admin", "Owner Grant VIP", "Owner Grant Cool Person", "Owner Remove Role",
            "Whitelist Spawn Picked Item At Hand", "Whitelist Spawn Picked Prefab At Hand", "Whitelist Play Picked Effect At Hand", "Whitelist Light Fire At Hand", "Whitelist Blast At Hand", "Whitelist Splash At Hand", "Whitelist Smoke Puff At Hand", "Whitelist Smoke Burst At Hand", "Whitelist Fire Projectile From Hand",
            "Giant Water Ball", "Bot Movement", "Bag Of Held Item", "Item Kit Bag", "Increase Sell Value", "Sell From Anywhere", "Dev Mode", "Il2Cpp Dump",
            "Start Tutorial",
    };

    inline constexpr const char* kMenuSettingGroups[] = {"Menu", "Color", "Animation", "Sound", "Notification", "Laser Panel"};

    inline constexpr Place kModSettingGroups[] = {
            {"Movement", ""},
            {"Platform", "Movement"},
            {"Car", ""},
            {"Aircraft", "Car"},
            {"Engine Sound", "Car"},
            {"Teleport", ""},
            {"Yourself", ""},
            {"Visual", ""},
            {"Item", ""},
            {"Spawning", "Item"},
            {"Bag", "Item"},
            {"Builder", "Item"},
            {"Abilities", ""},
            {"Water Shapes", "Abilities"},
            {"Water Stream", "Abilities"},
            {"Rain", "Abilities"},
            {"Flood", "Abilities"},
            {"Red And Blue", "Abilities"},
            {"Black Hole", "Abilities"},
{"Gun", ""},
            {"Weapons", ""},
            {"Power", ""},
            {"Air Strike", "Power"},
            {"Missiles", "Power"},
            {"Domain", "Power"},
            {"Jutsus", ""},
            {"Dragon Ball", ""},
            {"Wings", ""},
            {"Emotes", ""},
            {"Pet", ""},
            {"Music", ""},
            {"Rock Printer", ""},
            {"Silly Bot", ""},
            {"Whitelist", ""},
            {"Online", ""},
            {"Experimental", ""},
            {"Water Ball", "Experimental"},
    };

    inline constexpr Place kSettingsOf[] = {
            {kMovement, "Movement"},
            {kCar, "Car"},
            {kAircraft, "Aircraft"},
            {kTeleport, "Teleport"},
            {kSelf, "Yourself"},
            {kRig, "Yourself"},
            {kVisual, "Visual"},
            {kEsp, "Visual"},
            {kItems, "Item"},
            {kSpawnItems, "Item"},
            {kBags, "Bag"},
            {kEditItems, "Item"},
            {kAbilities, "Abilities"},
            {kLoot, "Item"},
            {kBuilder, "Builder"},
            {kPrefabs, "Spawning"},
{kWeapons, "Weapons"},
            {kPowers, "Power"},
            {kJutsus, "Jutsus"},
            {kDragonBall, "Dragon Ball"},
            {kFun, "Wings"},
            {kEmotes, "Emotes"},
            {kPets, "Pet"},
            {kMusic, "Music"},
            {kRock, "Rock Printer"},
            {kOnline, "Online"},
            {kWhitelist, "Whitelist"},
            {kExperimental, "Experimental"},
    };
}
