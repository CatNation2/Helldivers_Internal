#pragma once
#include <unordered_map>
#include <string>
#include <vector>

#include "../../dependencies/CRC/CRC.h"

#define PLAYER	1981546975
#define WARRIOR	1604512027
#define STALKER 1400806676
#define SCAVENGER 1525367893
#define HUNTER 1857696424
#define POUNCER 1923181688
#define SOLDIER 430537659
#define HIVE_GUARD 3680449901
#define BROOD_COMMANDER 3726071816

// Larger units
#define CHARGER
#define CHARGER_BEHEMOTH
#define CHARGER_TYRANT
#define IMPALER 4194571182
#define BILE_TITAN 1502554693
#define SPORE_CHARGER

// Bile bugs
#define BILE_SPEWER 83289967
#define BILE_TROOPER
#define BILE_WARRIOR 3541389770

#define ALPHA_COMMANDER
#define ALPHA_WARRIOR 

// Special variants
#define SHRIEKER 3791559723
#define BOMBER
#define ACID_SPEWER 26779131
#define EXPLODER 2575795323
#define PRED_HUNTER
#define PRED_STALKER
#define SPORE_SCAVENGER 2112873079
#define SPORE_WARRIOR 3781678808
#define SPORE_POUNCER 2134289699

struct BonePair
{
    const char* a; 
    const char* b; 
};

typedef struct UnitInfo
{
    const char* name; 
    std::vector<BonePair> bonePairs;
};

// Default bones 
static const std::vector<BonePair> DefaultBones = { { "root", "root" } };
static const std::vector<BonePair> HumanBones = {
    // Core body
    { "hips", "root" },
    { "spine1", "hips" },
    { "spine2", "spine1" },
    { "chest", "spine2" },
    { "neck", "chest" },
    { "head", "neck" },

    // Right arm
    { "r_clavicle", "chest" },
    { "r_shoulder", "r_clavicle" },
    { "r_elbow", "r_shoulder" },
    { "r_hand", "r_elbow" },

    // Left arm
    { "l_clavicle", "chest" },
    { "l_shoulder", "l_clavicle" },
    { "l_elbow", "l_shoulder" },
    { "l_hand", "l_elbow" },

    // Right leg
    { "r_thigh", "hips" },
    { "r_knee", "r_thigh" },
    { "r_foot", "r_knee" },

    // Left leg
    { "l_thigh", "hips" },
    { "l_knee", "l_thigh" },
    { "l_foot", "l_knee" },
};

inline UnitInfo defaultUnit = { "unknown", DefaultBones };


static const std::unordered_map<uint32_t, UnitInfo> UnitTypeMap = {

    { PLAYER,        { "player", HumanBones} },
    { WARRIOR,       { "warrior", DefaultBones } },
    { STALKER,       { "stalker", DefaultBones } },
    { SCAVENGER,     { "scavenger", DefaultBones } },
    { HUNTER,        { "hunter", DefaultBones } },
    { POUNCER,       { "pouncer", DefaultBones } },
    { SOLDIER,       { "soldier", DefaultBones } },
    { HIVE_GUARD,    { "hive_guard", DefaultBones } },

    // Larger units
    { IMPALER,       { "impaler", DefaultBones } },
    { BILE_TITAN,    { "bile_titan", DefaultBones } },

    // Bile bugs
    { BILE_WARRIOR,  { "bile_warrior", DefaultBones } },
    { BILE_SPEWER,   { "bile_spewer", DefaultBones } },
    // Special variants
    { BROOD_COMMANDER, { "brood_commander", DefaultBones } },
    { SHRIEKER,        { "shrieker", DefaultBones } },
    { ACID_SPEWER,     { "acid_spewer", DefaultBones } },
    { EXPLODER,        { "exploder", DefaultBones } },

    { SPORE_SCAVENGER, { "spore_scavenger", DefaultBones } },
    { SPORE_WARRIOR,   { "spore_warrior", DefaultBones } },
    { SPORE_POUNCER,   { "spore_pouncer", DefaultBones } }
};

/*
StingrayEntityRoot //bugs
FbxAxisSystem_ConvertNode //bugs
boss //bugs
spine1
hips
boss_aim 
spine2
chest
r_clavicle
l_clavicle
l_foot
l_shoulder //only some bugs
r_shoulder //only some bugs
r_elbow
r_hand
l_elbow
attach_hand_r
l_hand
r_foot
attach_hand_l
r_knee
r_thigh
climb_ref
weapon_aim
l_knee
l_thigh
attach_intelpad
root //bugs
aim_weapon
attach_weapon
r_ball
l_ball
neck
head_aim
head
r_hand_twist
r_thumb_finger1
r_index_finger1
r_middle_finger1
r_ring_finger1
r_pinky_finger1
cape2
cape3
l_middle_finger1
attach_knife
r_shoulder_twist
cape7
l_pinky_finger1
cape6
cape1
cape5
l_ring_finger1
cape4
cape8
attach_samplepouch
backpack
l_index_finger1
pistol
l_thumb_finger1
l_pinky_finger2
l_thumb_finger2
l_shoulder_twist
r_thumb_finger2
sling
r_shoulderarmour
l_index_finger2
r_thumb_finger3
r_index_finger2
target_designator
r_index_finger3
l_shoulderarmour
support_mg
r_middle_finger2
l_middle_finger2
l_ring_finger2
l_hand_twist
r_pinky_finger3
r_pinky_finger2
r_ring_finger3
r_ring_finger2
r_middle_finger3
support
attach_cam_1
r_toe
l_toe
l_thumb_finger3
l_pinky_finger3
l_ring_finger3
l_middle_finger3
l_index_finger3*/