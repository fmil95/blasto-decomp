#ifndef WORLD_H
#define WORLD_H

/*
 * world.h: the records the game world is made of (entities, levels, their cells and faces, the
 * game's state, weapons, script threads) and the constants that go with them.
 *
 * The layouts and names come from rubixcube6's decompilation (https://github.com/rubixcube6/blasto-decomp).
 * Many modules still see parts of these records through their own older types.
 */

#include "blasto.h"
#include "psyq.h"

struct ScriptOwner;
struct ScriptModule;
struct ScriptExport;
struct ScriptSection;
struct StackSegment;
struct GpThread;
struct BindingLink;
struct EventBinding;
struct CallFrame;
struct ScriptObject;
struct EntitySound;
struct TextureImage;
struct ModelTexture;
struct BlfHeader;
struct BlfCellHeader;
struct LevelFace;
struct TaggedFace;
struct TaggedFaces;
struct CellFaces;
struct LevelCell;
struct CellFile;
struct LevelLink;
struct BlfObject;
struct SpawnEntry;
struct Waypoint;
struct NmcLevel;
union CellState;
struct LevelNode;
struct BofHeader;
struct BloHeader;
struct EntityModel;
struct EntityTexture;
struct EntityTarget;
struct PlayerEntity;
struct CameraMode;
struct GameState;
struct PadWord;
struct ColouredFace;
struct ClassSocket;
struct EntityClass;
struct AnimationMarker;
struct AnimationClip;
union AnimationRecord;
struct MapPicture;
struct Weapon;
struct Breadcrumb;
struct ClipHeights;

/* The head of every record a script can drive: an entity, a group of tagged faces, a level, the game's state, a script
   object.  D_800CDC64 points 16 bytes into it, just behind these. */
typedef struct ScriptOwner
{
    /* 0x00 */ struct GpThread *threads;      /* its threads, the newest first */
    /* 0x04 */ struct EventBinding *bindings; /* what it does on which event */
    /* 0x08 */ char pad_08[4];
    /* 0x0C */ struct CallFrame *call_frames; /* the arguments of the calls made to it */
    /* 0x10 */ u8 pad_10[3];
    /* 0x13 */ u8 request_serial; /* of the read of its model that runs (func_80052FC8); 0: none */
} ScriptOwner;                    /* size 0x14 */

/* A script file (func_800622F0). */
typedef struct ScriptModule
{
    /* 0x00 */ struct ScriptModule *next, *previous;
    /* 0x08 */ struct ScriptSection *sections;
    /* 0x0C */ struct ScriptSection *common; /* the section named COMMON, always loaded */
    /* 0x10 */ s32 users;                    /* threads and bindings that run its code */
    /* 0x14 */ char name[16];
    /* 0x24 */ struct OpenFile *file;
} ScriptModule; /* size 0x48 */

/* What a section offers by name (func_8006308C): 20 bytes, the list ends at an empty name. */
typedef struct ScriptExport
{
    /* 0x00 */ char name[8];
    /* 0x08 */ char kind[8]; /* "OBJ", "LEVEL", "TAGGED", ... */
    /* 0x10 */ u16 position; /* where its code starts, in words */
    /* 0x12 */ char pad_12[2];
} ScriptExport; /* size 0x4C */

/* A section of a script file: its code is loaded when it is needed (func_80061E6C). */
typedef struct ScriptSection
{
    /* 0x00 */ struct ScriptSection *next, *previous;
    /* 0x08 */ struct ScriptModule *module;
    /* 0x0C */ s32 users;
    /* 0x10 */ char name[8];
    /* 0x18 */ s32 export_count;
    /* 0x1C */ struct ScriptExport *exports;
    /* 0x20 */ s32 *code;
    /* 0x24 */ s32 file_offset, file_size; /* where it is in the file */
    /* 0x2C */ s32 exports_size;           /* the code starts behind the exports */
    /* 0x30 */ s32 code_size;
    /* 0x34 */ s32 buffer_start; /* where it begins in the read buffer: a read starts at a sector */
    /* 0x38 */ u8 pad_38[12];
    u32 loaded : 1;
    u32 loading : 1;
    u32 goes : 1; /* when nothing uses it any more */
} ScriptSection;  /* size 0x4C */

/* Eight entries of a thread's stack; a full one gets another in front of it (func_80062834). */
typedef struct StackSegment
{
    /* 0x00 */ struct StackSegment *next, *previous;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 values[8];
    /* 0x2C */ void *addresses[8]; /* of the variables the values came from; 0: the value stands alone */
} StackSegment;                    /* size 0x8 */

/* A running script thread (76 bytes; the running one is gp_thread, gpvm.h); a script call leaves its result in it. */
typedef struct GpThread
{
    /* 0x00 */ struct GpThread *next, *previous; /* all threads */
    /* 0x08 */ struct GpThread *older, *newer;   /* the owner's threads, or the children of one parent */
    /* 0x10 */ struct GpThread *parent, *children;
    /* 0x18 */ struct EventBinding *bindings; /* the bindings that end with it */
    /* 0x1C */ StackSegment *return_stack;
    /* 0x20 */ StackSegment *stack; /* arguments and local variables */
    /* 0x24 */ ScriptSection *section;
    /* 0x28 */ s32 export_index;
    /* 0x2C */ s32 position;   /* the next instruction, in words */
    /* 0x30 */ s16 sleep_time; /* frames, while it is asleep */
    /* 0x32 */ s16 suspended;
    /* 0x34 */ struct ScriptOwner *owner;
    /* 0x38 */ char name[8];
    /* 0x40 */ s32 result;
    /* 0x44 */ struct ScriptOwner *other_owner; /* not 0: the record it drives for now in place of its owner */
    s32 ended : 1;                              /* it is freed in the next round */
    s32 woken : 1;
    s32 asleep : 1;
} GpThread; /* size 0x6C */

/* The place of a binding in the list of all of them. */
typedef struct BindingLink
{
    /* 0x00 */ struct BindingLink *next, *previous;
} BindingLink; /* size 0x30 */

/* The code an owner runs on an event (func_80063754; 108 bytes).  Events from 65536 on reach every owner. */
typedef struct EventBinding
{
    /* 0x00 */ struct EventBinding *next, *previous;               /* the owner's */
    /* 0x08 */ struct EventBinding *next_global, *previous_global; /* those of the events that reach every owner */
    /* 0x10 */ struct EventBinding *next_of_thread, *previous_of_thread;
    /* 0x18 */ BindingLink all;
    /* 0x20 */ u8 pad_20[8];
    /* 0x28 */ GpThread *thread; /* it ends with this thread; 0: with its owner */
    /* 0x2C */ u8 pad_2C[16];
    /* 0x3C */ ScriptSection *section;
    /* 0x40 */ s32 export_index;
    /* 0x44 */ s32 position;
    /* 0x48 */ char pad_48[2];
    /* 0x4A */ s16 suspended;
    /* 0x4C */ struct ScriptOwner *owner;
    /* 0x50 */ u8 pad_50[20];
    /* 0x64 */ s32 event;
    u32 stays : 1;   /* after the event */
    u32 started : 1; /* its thread was started suspended */
} EventBinding;      /* size 0xA4 */

/* The arguments of a call to an owner, for its script to read (func_80062540; 48 bytes). */
typedef struct CallFrame
{
    /* 0x00 */ struct CallFrame *next, *previous;
    /* 0x08 */ struct ScriptOwner *caller;
    /* 0x0C */ s32 event;
    /* 0x10 */ s32 arguments[8];
} CallFrame; /* size 0x30 */

/* An object without a model that scripts share by name (func_8006665C; 164 bytes). */
typedef struct ScriptObject
{
    /* 0x00 */ ScriptOwner scripts;
    /* 0x14 */ struct ScriptObject *next, *previous;
    /* 0x1C */ char name[8];
    /* 0x24 */ s32 argument;
    /* 0x28 */ struct PlayerEntity *users; /* the entities that hold it */
    /* 0x2C */ u8 pad_2C[48];
    /* 0x5C */ struct GameState *game;
    /* 0x60 */ u8 pad_60[64];
    /* 0xA0 */ s16 busy; /* it is not freed yet: it gets EVENT_KILLED instead */
    /* 0xA2 */ char pad_A2[2];
} ScriptObject; /* size 0xC */

/* The 24-byte record of one sound-load callback (a record of D_800CCE08): its state and the offset added to the data read. */
typedef struct
{
    s32 state;
    s32 pad_04[4];
    s32 data_offset;
} SoundLoadTask;

#define SOUND_STOPPING 1   /* EntitySound.flags: it fades out; its volume does not follow the distance any more */
#define SOUND_DOPPLER  666 /* EntitySound.tag of the sounds that func_800780B8 bends */
/* A sound an entity plays: on the entity's own list and on the list of all of them. */
typedef struct EntitySound
{
    /* 0x00 */ struct EntitySound *next, *previous;
    /* 0x08 */ struct EntitySound *all_next, *all_previous;
    /* 0x10 */ s32 flags;
    /* 0x14 */ s32 pad14;
    /* 0x18 */ s32 bank;
    /* 0x1C */ s32 voice; /* what func_80073464 gave */
    /* 0x20 */ s32 tag;   /* how the scripts ask for it; SOUND_DOPPLER: its note follows its speed */
    /* 0x24 */ s32 timer;
    /* 0x28 */ s32 volume_adjust; /* added to the volume set by distance (func_80078044) */
    /* 0x2C */ s32 note_adjust;   /* added to the note (func_800780B8, the scripts) */
} EntitySound;                    /* size 0x28 */

/* Where a texture sits in video memory. */
typedef struct
{
#ifdef PLATFORM_PC
    /* The three words, as GCC lays them out (see EntityClass). */
    u32 width : 8;
    u32 height : 8;
    u32 x : 10;
    u32 : 0;
    u32 y : 10;
    u32 bits : 4;
    u32 : 2;
    u32 cell : 8;
    u32 column : 8;
    u32 row : 8;
    u32 clut : 12;
    u32 level : 4;
    u32 mask : 8;
#else
    /* 0x00 */ u8 width;
    /* 0x01 */ u8 height;
    u32 x : 10;
    u32 y : 10;
    u32 bits : 4;
    /* 0x06 */ u8 cell; /* the allocator's cell number at its level */
    /* 0x07 */ u8 column;
    /* 0x08 */ u8 row;
    u32 clut : 12;
    u32 level : 4;
    /* 0x0B */ u8 mask; /* the quarters of the cell it takes */
#endif
} TextureImage;         /* size 0x6C */
#ifdef PLATFORM_PC
typedef char TextureImage_size_check[sizeof(TextureImage) == 0xC ? 1 : -1];
#endif

/* A texture of a model or a level in video memory (40 bytes; D_800D11E0 holds a level's 190). */
typedef struct ModelTexture
{
    /* 0x00 */ TextureImage image;
    u32 clut_x : 10;
    u32 clut_y : 10;
    u32 bits : 4;
#ifdef PLATFORM_PC
    u32 flags : 8; /* in the last byte of the word */
#else
    /* 0x0F */ u8 flags; /* TEXTURE_HAS_PLACE ... */
#endif
    /* 0x10 */ u8 u, v;  /* its corner in the texture page */
    /* 0x12 */ u8 width, height;
    /* 0x14 */ u16 texture_page, clut;
    /* 0x18 */ s16 users;       /* the cells that show it */
    /* 0x1A */ s16 level_users; /* the levels and models that list it; 0: a free record */
    /* 0x1C */ u8 pad_1C[4];
    /* 0x20 */ char name[8];
} ModelTexture; /* size 0x60 */
#ifdef PLATFORM_PC
typedef char ModelTexture_size_check[sizeof(ModelTexture) == 0x28 ? 1 : -1];
#endif

/* The head of a .BLF level file. */
typedef struct BlfHeader
{
    /* 0x00 */ s32 cells_x, cells_y, cells_z; /* cells_y is always 1 */
    /* 0x0C */ s32 origin_x, origin_y, origin_z;
    /* 0x18 */ s32 cell_size_x, cell_size_y, cell_size_z;
    /* 0x24 */ s32 file_size;
    /* 0x28 */ s32 cells_end;
    /* 0x2C */ s32 names_offset; /* the 64 names of its tagged faces' scripts */
    /* 0x30 */ s32 objects_offset, object_count;
    /* 0x38 */ s32 markers_offset, marker_count;
    /* 0x40 */ s32 texture_count;
    /* 0x44 */ s32 links_offset, link_count;
    /* 0x4C */ s32 version;
    /* 0x50 */ s32 texture_names_offset;
    /* 0x54 */ s32 pad_54[6];
} BlfHeader; /* size 0x38 */

/* The head of a cell, in the file's table and in front of the cell's data.  Of the 20 face types a level uses 1 (three
   colours), 3 (textured) and 17 (textured, both sides). */
typedef struct BlfCellHeader
{
    /* 0x00 */ s32 data_offset;
    /* 0x04 */ s16 face_counts[20];
    /* 0x2C */ s16 drawn_counts[20]; /* the rest are only collided with */
    /* 0x54 */ s16 texture_count;
    /* 0x56 */ char pad_56[2];
    /* 0x58 */ s32 textures_offset;
    /* 0x5C */ s32 texture_data_size; /* in the file, of the pictures; in the file's table, of the list of them */
} BlfCellHeader;                      /* size 0x4C */

/* A face as the level and the models store it.  The vertices are packed one word each with the face's own data in every
   fourth halfword.  Three colours follow the core (type 1), for a textured face the texture coordinates as well. */
typedef struct LevelFace
{
    /* 0x00 */ s16 normal_x, normal_y, normal_z;
    /* 0x06 */ s16
        plane_distance; /* of its plane from the cell's corner, along the normal; and how the plane lies (PLANE_LEVEL ...) */
    /* 0x08 */ s16 x0, y0, z0;
    /* 0x0E */ s16 ground; /* GROUND_KIND ..., FACE_OPEN ...; bits 10-15: the name of its script, from 1 */
    /* 0x10 */ s16 x1, y1, z1;
    /* 0x16 */ u16 tag; /* the upper byte: the tag scripts know it by */
    /* 0x18 */ s16 x2, y2, z2;
    /* 0x1E */ u16 farther_back; /* bits 0-3: how much farther back it is sorted, in steps of 32; bits 4-7: 0 */
    /* 0x20 */ CVECTOR colours[3];
    /* 0x2C */ u8 u0, v0;
    /* 0x2E */ u16 clut;
    /* 0x30 */ u8 u1, v1;
    /* 0x32 */ u16 texture_page;
    /* 0x34 */ u8 u2, v2;
    /* 0x36 */ u16 texture; /* index in the level's texture_slots */
} LevelFace;                /* size 0xC0 */

/* A face scripts can change (76 bytes): what it looked like when it was loaded. */
typedef struct TaggedFace
{
    /* 0x00 */ struct TaggedFace *next, *previous; /* the group's */
    /* 0x08 */ struct TaggedFace *next_in_cell, *previous_in_cell;
    /* 0x10 */ struct TaggedFaces *group;
    /* 0x14 */ struct LevelCell *cell;    /* 0: the face of a model */
    /* 0x18 */ SVECTOR corners[3];        /* relative to position */
    /* 0x30 */ VECTOR position;           /* the cell's corner; 0 for a model */
    /* 0x40 */ u8 u0, v0, u1, v1, u2, v2; /* relative to the texture's corner */
    /* 0x46 */ u8 tag;
    /* 0x47 */ u8 type; /* SHAPE_G3, SHAPE_GT3 or SHAPE_HIDDEN */
    /* 0x48 */ LevelFace *face;
} TaggedFace; /* size 0x10 */

/* The faces of one cell, or of one entity's model, that share a script and a number; the script drives the group
   (192 bytes). */
typedef struct TaggedFaces
{
    /* 0x00 */ ScriptOwner scripts;
    /* 0x14 */ struct TaggedFaces *next, *previous;                 /* all groups */
    /* 0x1C */ struct TaggedFaces *next_sibling, *previous_sibling; /* those of the cell or the entity */
    /* 0x24 */ struct PlayerEntity *entity;                         /* 0: the faces of a level's cell */
    /* 0x28 */ s32 name; /* the script's name, from 1, in the level's or the model's list */
    /* 0x2C */ s32 number;
    /* 0x30 */ s32 face_count;
    /* 0x34 */ u8 pad_34[16];
    /* 0x44 */ s32 cell_loaded;           /* 1 while its cell is loaded */
    /* 0x48 */ s32 sprites, more_sprites; /* sprite records, four each, let go with it; no code sets them */
    /* 0x50 */ VECTOR position;           /* where it stands (func_80080DD0) */
    /* 0x60 */ struct LevelNode *level;
    /* 0x64 */ u8 pad_64[4];
    /* 0x68 */ struct LevelCell *cell;
    /* 0x6C */ TaggedFace *faces;
    /* 0x70 */ struct EntityTexture *textures; /* those its script gave it by name (func_800815DC) */
    /* 0x74 */ struct EntitySound *sounds;
    /* 0x78 */ u8 pad_78[4];
    /* 0x7C */ struct GameState *game;
    /* 0x80 */ u8 pad_80[64];
} TaggedFaces; /* size 0x34 */

/* How many faces a cell in memory has. */
typedef struct CellFaces
{
    /* 0x00 */ s32 data_offset;
    /* 0x04 */ s16 coloured_count, textured_count, two_sided_count;    /* faces that are drawn */
    /* 0x0A */ s16 coloured_hidden, textured_hidden, two_sided_hidden; /* and those only collided with */
} CellFaces;                                                           /* size 0xC */

/* A cell of a level in memory: a level caches 100 of them, by its x and z modulo 10 (func_8006CA64). */
typedef struct LevelCell
{
    /* 0x00 */ BlfCellHeader *data;
    /* 0x04 */ CellFaces faces;
    /* 0x14 */ s32 texture_count;
    /* 0x18 */ s32 textures_file_offset;
    /* 0x1C */ s32 texture_data_size; /* nothing reads it */
    /* 0x20 */ s32 textures_offset;   /* in data */
    /* 0x24 */ s16 x;                 /* -1: free */
    /* 0x26 */ char pad_26[2];
    /* 0x28 */ s16 z;
    /* 0x2A */ char pad_2A[2];
    /* 0x2C */ TaggedFaces *tagged_groups;
    /* 0x30 */ TaggedFace *tagged_faces;
} LevelCell; /* size 0x10 */

/* Where a cell is in the file and how large. */
typedef struct CellFile
{
    /* 0x00 */ s32 offset, size;
    /* 0x08 */ u8 texture_count;
    /* 0x09 */ u8 pad_9[3];
} CellFile; /* size 0xB8 */

/* The passage to another level; its index is the passage's number. */
typedef struct LevelLink
{
    /* 0x00 */ s32 x, y, z;
    /* 0x0C */ s32 level;
} LevelLink; /* size 0x20 */

/* A model that belongs to the level file (184 bytes): first what a .BLO file begins with. */
typedef struct BlfObject
{
    /* 0x00 */ s32 size_x, size_y, size_z;
    /* 0x0C */ s32 centre_x, centre_y, centre_z;
    /* 0x18 */ s32 file_size;
    /* 0x1C */ u8 pad_1C[100];
    /* 0x80 */ s32 x, y, z;
    /* 0x8C */ u8 pad_8C[8];
    /* 0x94 */ char name[8];
    /* 0x9C */ s32 file_offset;
    /* 0xA0 */ char script[8];
    /* 0xA8 */ s32 radius; /* the length of its size, / 64 */
    /* 0xAC */ u8 pad_AC[12];
} BlfObject; /* size 0x10 */

/* Something a level can spawn (func_80055E20; 32 bytes). */
typedef struct SpawnEntry
{
    /* 0x00 */ struct SpawnEntry *next, *previous;
    /* 0x08 */ u8 model, script;            /* indices in the table of names */
    /* 0x0A */ u8 kind;                     /* SPAWN_ENEMY ... */
    /* 0x0B */ u8 attribute_mask[5];        /* which of its 36 attributes are not 0 */
    /* 0x10 */ s32 *attributes;             /* those, one after the other (func_80057D9C) */
    /* 0x14 */ s32 spawn_time;              /* not before this tick, or NEVER_AGAIN */
    /* 0x18 */ struct PlayerEntity *entity; /* what it spawned */
    /* 0x1C */ u16 distance;                /* spawned when the player is this near */
    /* 0x1E */ u8 unlimited;                /* it does not count as an enemy to spawn */
    /* 0x1F */ u8 spawn_count;
} SpawnEntry; /* size 0x11B0 */

/* A place on the ways of a level's entities. */
typedef struct Waypoint
{
    /* 0x00 */ s32 x, y, z;
    /* 0x0C */ s32 flags;
} Waypoint; /* size 0x4 */

/* The state of a level that a saved game keeps (func_80054904; 4528 bytes): what the level's .NMC file holds. */
typedef struct NmcLevel
{
    /* 0x00 */ s32 spawn_count;
    /* 0x04 */ SpawnEntry *spawn_entries;
    /* 0x08 */ s32 unused_word; /* taken over from the file; nothing reads it */
    /* 0x0C */ Waypoint waypoints[256];
    /* 0x100C */ u8 unused_block[256]; /* likewise; 0 in most files */
    /* 0x110C */ s16 timing_patterns
        [50]; /* 16 bits each; scripts go through them in time and are on or off by the bit they are at */
    /* 0x1170 */ u8 pad_1170[4];
    /* 0x1174 */ VECTOR starts[3];      /* where the player enters */
    /* 0x11A4 */ s32 start_headings[3]; /* and the way the player faces there */
} NmcLevel;                             /* size 0x130 */

/* A cell's state, in the word a level keeps for it: what is done for it, and where what was read for it lies. */
typedef union CellState
{
    /* 0x00 */ s32 word;
    struct
    {
        /* 0x00 */ u8 address[3]; /* its textures', while they are read */
        /* 0x03 */ s8 step;       /* CELL_READING, ... */
    } parts;
} CellState; /* size 0xA0 */

/* A loaded level (func_8003AA70; 304 bytes). */
typedef struct LevelNode
{
    /* 0x00 */ ScriptOwner scripts;
    /* 0x14 */ struct LevelNode *next, *previous;
    /* 0x1C */ struct GameState *game;
    /* 0x20 */ BlfHeader *header;
    /* 0x24 */ CellState *cell_states; /* for each cell */
    /* 0x28 */ LevelCell *cells;       /* [100] */
    /* 0x2C */ BlfObject *objects;
    /* 0x30 */ struct OpenFile *file;
    /* 0x34 */ CellFile *cell_files;
    /* 0x38 */ VECTOR *markers; /* places scripts know by number */
    /* 0x3C */ NmcLevel *saved;
    /* 0x40 */ LevelLink *links;       /* [150] */
    /* 0x44 */ char (*tag_names)[8];   /* [64]: the scripts of its tagged faces */
    /* 0x48 */ SpawnEntry *next_spawn; /* func_80058024 goes on from here */
    /* 0x4C */ s16 *flag_numbers;      /* [64]: the flags set from the start */
    /* 0x50 */ u8 *flags;              /* [512]: the scripts' */
    /* 0x54 */ u8 *map;                /* a bit for each cell: seen */
    /* 0x58 */ struct EntitySound *sounds;
    /* 0x5C */ s16 *texture_slots;
    /* 0x60 */ char (*texture_names)[8];
    /* 0x64 */ u8 *read_buffer; /* func_8005757C's */
    /* 0x68 */ VECTOR offset;   /* what to take from the file's positions so that the levels meet */
    /* 0x78 */ s32 number;
    /* 0x7C */ s32 serial; /* tells two loads of one level apart */
    /* 0x80 */ s32 start_time;
    /* 0x84 */ s32 loaded; /* LEVEL_READING ... */
    /* 0x88 */ s32 visible;
    /* 0x8C */ s32 leaving_since; /* the frame in which its spawns were freed; -1: it is not being left */
    /* 0x90 */ s32 faces_reach;   /* how far above and below the camera its faces are drawn (func_8007DAE8), 0: 9500 */
    /* 0x94 */ s32
        enemies_left; /* spawns of enemies that are not over, counted by func_80058024 in a round through the list; -1: none
				   was left and the script newcont has given a continue; -2 at first */
    /* 0x98 */ s32 enemy_count;   /* all spawns of enemies in its .NMC file; -2 until it is read */
    /* 0x9C */ s32 waiting_cells; /* read, not yet ready to draw */
    /* 0xA0 */ s32 draw_distance;
    /* 0xA4 */ u8 pad_A4[96];
    /* 0x104 */ s32 reads_running;
    /* 0x108 */ s32 texture_reads_running;
    /* 0x10C */ s32 background_red, background_green, background_blue;
    /* 0x118 */ s32 background;        /* the number of its picture */
    /* 0x11C */ VECTOR start_position; /* where the player starts */
    /* 0x12C */ s32 ready;             /* its .NMC file is read */
} LevelNode;                           /* size 0xB8 */

/* The head of a .BOF file, a jointed model (160 bytes). */
typedef struct BofHeader
{
    /* 0x00 */ s32 magic; /* 0x0BADCAFE */
    /* 0x04 */ s32 joint_count;
    /* 0x08 */ s32 frame_count;
    /* 0x0C */ s32 version; /* 0x103 */
    /* 0x10 */ s32 frame_size;
    /* 0x14 */ s32 file_size;
    /* 0x18 */ s32 face_counts[20];
    /* 0x68 */ s32 texture_count;
    /* 0x6C */ s32 textures_offset;
    /* 0x70 */ s32 textures_end; /* the loaded copy leaves the textures out */
    /* 0x74 */ s32 pad_74[7];
    /* 0x90 */ s32 faces_offset;
    /* 0x94 */ s32 vertices_offset; /* the vertices of each joint */
    /* 0x98 */ s32 frames_offset;
    /* 0x9C */ s32 joints_offset;
} BofHeader; /* size 0x64 */

/* The head of a .BLO file, a model without joints (184 bytes). */
typedef struct BloHeader
{
    /* 0x00 */ s32 size_x, size_y, size_z;
    /* 0x0C */ s32 centre_x, centre_y, centre_z;
    /* 0x18 */ s32 file_size;
    /* 0x1C */ s32 face_counts[20];
    /* 0x6C */ s32 texture_count;
    /* 0x70 */ s32 textures_offset;
    /* 0x74 */ s32 faces_offset;
    /* 0x78 */ s32 file_end;
    /* 0x7C */ s32 textures_size; /* ; the loaded copy leaves the textures out */
    /* 0x80 */ u8 pad_80[16];
    /* 0x90 */ u8 shared_textures; /* its textures are found by name, not in the file */
    /* 0x91 */ u8 first_marker;    /* among the level's; func_80066078 */
    /* 0x92 */ u8 marker_count;    /* how many of them are its own */
    /* 0x93 */ u8 pad_93;
    /* 0x94 */ char name[8]; /* the object's, as in BlfObject */
    /* 0x9C */ u8 pad_9C[20];
    /* 0xB0 */ s32 unused_word; /* only func_8008674C reads it, which no script calls; 0 in all but four of the files */
    /* 0xB4 */ char pad_B4[4];
} BloHeader; /* size 0xC */

/* A loaded model, by name (func_80085774, func_8004DF88; 100 bytes). */
typedef struct EntityModel
{
    /* 0x00 */ ScriptOwner scripts;
    /* 0x14 */ struct EntityModel *next, *previous;
    /* 0x1C */ u8 name[24]; /* a number in it tells variants apart (func_8003ED60) */
    /* 0x34 */ s32 face_count;
    /* 0x38 */ s16 users; /* entities; at 0 it may be freed */
    /* 0x3C */ s32 texture_count;
    /* 0x40 */ s32 joint_count;
    /* 0x44 */ u8 pad_44[4];
    /* 0x48 */ s32 last_use;     /* the tick */
    /* 0x4C */ s32 vertex_count; /* of all joints; nothing reads it */
    /* 0x50 */ u8 pad_50[4];
    /* 0x54 */ BofHeader *jointed; /* one of the two is 0 */
    /* 0x58 */ BloHeader *solid;
    /* 0x5C */ char (*tag_names)[8]; /* the scripts of its tagged faces */
    /* 0x60 */ ModelTexture *textures;
} EntityModel; /* size 0x14 */

/* A texture an entity holds by name: a record of D_800CCC80's pool on the entity's list (func_8003D328). */
typedef struct EntityTexture
{
    /* 0x00 */ char name[8];
    /* 0x08 */ struct EntityTexture *next;
} EntityTexture; /* size 0x490 */

/* What an entity turns, aims or looks at. */
typedef struct EntityTarget
{
    /* 0x00 */ struct PlayerEntity *entity; /* 0: the point x, y, z; 1: the angles x, y, z */
    /* 0x04 */ s32 x, y, z;
    /* 0x10 */ s32 speed;
} EntityTarget; /* size 0x10 */

/* An entity: the player, the camera, everything a level spawns (func_8003F728; 1168 bytes).  Scripts read and write its
   fields by offset, so several serve other purposes there. */
typedef struct PlayerEntity
{
    /* 0x00 */ ScriptOwner scripts;
    /* 0x14 */ struct PlayerEntity *sibling, *previous_sibling;    /* func_8003E09C walks sibling and child */
    /* 0x1C */ struct PlayerEntity *next_active, *previous_active; /* all entities */
    /* 0x24 */ struct PlayerEntity *parent;                        /* func_8003E3A8 follows it up to the root */
    /* 0x28 */ struct PlayerEntity *child;
    /* 0x2C */ struct PlayerEntity *watched; /* whom the camera follows */
    /* 0x30 */ u8 pad_030[8];
    /* 0x38 */ struct TaggedFaces *tagged_groups;
    /* 0x3C */ struct ScriptObject *object; /* the shared object it holds */
    /* 0x40 */ struct PlayerEntity *next_object_user, *previous_object_user;
    /* 0x48 */ struct LevelNode *level; /* the level that spawned it */
    /* 0x4C */ u8 pad_04C[4];
    /* 0x50 */ struct SpawnEntry *spawn_entry;
    /* 0x54 */ struct PlayerEntity *other; /* who attacked it, whom it shoots at, ...: the scripts' */
    /* 0x58 */ struct PlayerEntity *second_target, *third_target; /* a shot's, behind `other` */
    /* 0x60 */ struct PlayerEntity *companion; /* it plays this one's animations along with it (func_8007A8A4) */
    /* 0x64 */ struct EntityModel *model;
    /* 0x68 */ struct GameState *game;
    /* 0x6C */ void *model_faces;
    /* 0x70 */ void *other_faces;            /* drawn in place of the model's */
    /* 0x74 */ struct BloHeader *baked_pose; /* the model's faces in one pose (func_8005045C) */
    /* 0x78 */ void *shown_face;             /* made by func_80064DE8 */
    /* 0x7C */ void *
        *block_to_free; /* where the address of a block stands that is freed with it; only a script could set it */
    /* 0x80 */ MATRIX matrix;                              /* its place in the view */
    /* 0xA0 */ void (*think)(struct PlayerEntity *entity); /* called every frame (func_80041854) */
    /* 0xA4 */ struct EntityModel *second_model;           /* its vertices are drawn in place of the first's */
    /* 0xA8 */ u8 script_bytes[16]; /* the scripts' (func_8005E51C); first the spawn entry's attributes 7-10 */
    /* 0xB8 */ u8 pad_0B8[12];
    /* 0xC4 */ s32 defined_class;       /* the class a CHARDEF script is filling in */
    /* 0xC8 */ s32 flags;               /* ENTITY_ARMOURED ... */
    /* 0xCC */ s32 shadow_effect;       /* the sprite of its plain shadow; 666: to be spawned */
    /* 0xD0 */ s32 bound_y;             /* the height of the floor below it, also while it rises (func_8005B73C) */
    /* 0xD4 */ s32 shadow_size;         /* the nearer the floor, the larger */
    /* 0xD8 */ s32 other_floor_face;    /* the floor found while shadow_effect is set */
    /* 0xDC */ s32 shadow_enabled;      /* 0: the plain shadow is hidden, as while the real one is drawn */
    /* 0xE0 */ u_long shadow_list[2];   /* what is drawn into its shadow, a list for each buffer */
    /* 0xE8 */ s32 clip_low, clip_high; /* only its part between these heights is drawn, when they differ */
    /* 0xF0 */ VECTOR offset;           /* turned by func_8005F600 */
    /* 0x100 */ VECTOR home_position;   /* where it was spawned */
    /* 0x110 */ s32 contact_kind;       /* what touching it does (func_8004B634), one bit each */
    /* 0x114 */ s32 contact_flags;      /* what it touches now */
    /* 0x118 */ s32 floor_face, wall_face, ridden_face; /* the faces it touches: cell and index (func_800589CC) */
    /* 0x124 */ s16 unused_cell_x, floor_cell_x, wall_cell_x, ridden_cell_x;
    /* 0x12C */ s16 unused_cell_z, floor_cell_z, wall_cell_z,
        ridden_cell_z; /* func_800589CC counts them from 1: the first is only set to 0 */
    /* 0x134 */ u8 pad_134[4];
    /* 0x138 */ struct LevelNode *floor_level, *wall_level, *ridden_level;
    /* 0x144 */ struct PlayerEntity *unused_entity, *floor_entity, *wall_entity,
        *ridden_entity; /* whose faces they are */
    /* 0x154 */ s16 gravity;
    /* 0x156 */ s16 ground_damping;
    /* 0x158 */ VECTOR damping;                  /* 4096: it stops at once */
    /* 0x168 */ s32 probe_mask;                  /* what func_8005B73C looks for */
    /* 0x16C */ s32 faces_kept, faces_keep_time; /* frames until func_8005B73C looks again */
    /* 0x174 */ VECTOR last_position;            /* after the last move */
    /* 0x184 */ VECTOR before_last_position;
    /* 0x194 */ s32 nearest_distance; /* reset by func_8005B73C */
    /* 0x198 */ s32 player_distance_squared;
    /* 0x19C */ s32 distance_squared;          /* from the view point, this frame (the sounds' volume and Doppler) */
    /* 0x1A0 */ s32 last_distance_squared;     /* the same, last frame */
    /* 0x1A4 */ s32 script_tag;                /* func_80064B30 finds entities by it */
    /* 0x1A8 */ EntityTarget track, aim, look; /* for the body, its aim and its head */
    /* 0x1E4 */ VECTOR safe_position;          /* the last place it stood on */
    /* 0x1F4 */ VECTOR position;
    /* 0x204 */ s16 width, height, ray_radius; /* from its class */
    /* 0x20A */ s16 radius;
    /* 0x20C */ SVECTOR
    middle; /* vy: how far its feet are below its place (func_800607A4): half its height when its place is its middle */
    /* 0x214 */ VECTOR push; /* what moving floors add, for one frame */
    /* 0x224 */ VECTOR velocity;
    /* 0x234 */ SVECTOR thrust; /* added to the velocity, turned by the rotation */
    /* 0x23C */ SVECTOR rotation;
    /* 0x244 */ u8 pad_244[16];
    /* 0x254 */ SVECTOR scale;               /* 4096 is full size */
    /* 0x25C */ VECTOR trail_position;       /* func_8008FB78 */
    /* 0x26C */ s32 sight_pitch;             /* the middle of what it sees, up or down */
    /* 0x270 */ s32 sight_extra, near_extra; /* added to the squares of the class's ranges */
    /* 0x278 */ u8 pad_278[4];
    /* 0x27C */ s32 surface_height; /* of the water; FAR_BELOW where there is none */
    /* 0x280 */ s32 tint;
    /* 0x284 */ s32 sort_offset; /* how much farther back its faces are sorted (func_8007CC2C, func_8007DAE8) */
    /* 0x288 */ s32 split_joint; /* the joints from here on follow the second animation; 0: all the first */
    /* 0x28C */ s32 root_height_fixed;
    /* 0x290 */ s16 frame_stepped;
    /* 0x292 */ s16 animation_rate;
    /* 0x294 */ s32 animation_state; /* ANIMATION_NEW ... */
    /* 0x298 */ s32 animation;
    /* 0x29C */ s32 second_state;
    /* 0x2A0 */ s32 second_animation;
    /* 0x2A4 */ s32 frame, next_frame; /* in 256ths */
    /* 0x2AC */ s32 second_frame, second_next_frame;
    /* 0x2B4 */ s32 frame_step;    /* 256: one frame a tick */
    /* 0x2B8 */ s32 animation_set; /* the player's: the way to move and its variant */
    /* 0x2BC */ u8 pad_2BC[4];
    /* 0x2C0 */ s32 last_animation_set;
    /* 0x2C4 */ s32 extra_set_played; /* 1: the set (5 and up) is one for an occasion, not for a way to move */
    /* 0x2C8 */ s32 class_index;      /* -1: none */
    /* 0x2CC */ u8 pad_2CC[4];
    /* 0x2D0 */ s32 unused_animation_word; /* set when the player's animations start; nothing reads it */
    /* 0x2D4 */ u8 pad_2D4[4];
    /* 0x2D8 */ s32 unused_animation_word_2; /* the same */
    /* 0x2DC */ u8 pad_2DC[4];
    /* 0x2E0 */ s32 second_class_index; /* whose animations the second animation is one of (func_8007B430) */
    /* 0x2E4 */ u8 pad_2E4[4];
    /* 0x2E8 */ s32 aim_joint, look_joint; /* joints turned by the angles here, not by the animation; 64: none */
    /* 0x2F0 */ s16 aim_turn_x, aim_turn_y, aim_turn_z;
    /* 0x2F6 */ s16 eye_height;
    /* 0x2F8 */ SVECTOR look_turn;
    /* 0x300 */ s32 body_joint;
    /* 0x304 */ s32 unused_joint; /* set by a script native; nothing reads it */
    /* 0x308 */ SVECTOR body_turn;
    /* 0x310 */ u8 pad_310[8];
    /* 0x318 */ s32 root_joint;
    /* 0x31C */ s32 scaled_joint; /* scaled by joint_scale */
    /* 0x320 */ VECTOR root_move; /* how far the animation moved the root joint */
    /* 0x330 */ VECTOR root_position;
    /* 0x340 */ VECTOR root_turn; /* its turn in the frame before (12 bits a circle) */
    /* 0x350 */ SVECTOR joint_scale;
    /* 0x358 */ s32 gun_joint, vehicle_joint;          /* the joints, from 1, they hang on */
    /* 0x360 */ struct PlayerEntity *gun, *vehicle;    /* the HUD looks at the second (func_8008A138) */
    /* 0x368 */ SVECTOR light_direction;               /* this entity's own third light direction */
    /* 0x370 */ u8 light_red, light_green, light_blue; /* and its colour */
    /* 0x373 */ u8 pad_373;
    /* 0x374 */ s32 free_calls; /* func_8003FBF8 lets the first two pass */
    /* 0x378 */ s32 shot_joint; /* the joint its class's shots start from */
    /* 0x37C */ s32 behaviour;  /* what func_8004BE8C does for it, one bit each */
    /* 0x380 */ s32 contacts;   /* all contacts since a script read it */
    /* 0x384 */ s16 probe_reach;
    /* 0x386 */ u8 pad_386[2];
    /* 36 bytes that each kind of entity uses in its own way.  The attributes of the spawn entry stand there first, as the
	   level's author set them; the scripts use the words by their offsets, for more kinds than the C does. */
    union
    {
        struct
        {
            /* 0x388 */ s32 attribute_4, attribute_5, attribute_6; /* the numbers func_80057D9C knows them by */
            /* 0x394 */ u8 pad_394[8];
            /* 0x39C */ s32 attribute_16, attribute_17, attribute_18, attribute_19;
        } spawned;
        struct
        {
            /* 0x388 */ s32 held_heading; /* VIEW_HELD: how the entity it turns around stands */
            /* 0x38C */ u8 pad_38C[8];
            /* 0x394 */ s16 view;         /* how it looks at what it watches (VIEW_BEHIND ...) */
            /* 0x396 */ s16 unused_start; /* 13 from the start; nothing reads it */
            /* 0x398 */ u8 pad_398[2];
            /* 0x39A */ s16 unused_accept; /* 0 when a new place is accepted; nothing reads it */
        } camera;
        struct
        {
            /* 0x388 */ u8 pad_388[8];
            /* 0x390 */ s32
                jump_speed; /* upwards: -60, with a companion -75, more while cross is held; 0: no jump runs */
            /* 0x394 */ s16
                animation_frames; /* how long the animation has run: a jump pushes for its first 5, a death ends after 30 */
            /* 0x396 */ s16 turn_frames; /* how long left or right has been held, 1 to 10: the turn is the faster */
            /* 0x398 */ s16 jump_frames; /* in which cross still jumps: 4 after the ground was left */
        } player;
        struct
        { /* the jet pack */
            /* 0x388 */ u8 pad_388[12];
            /* 0x394 */ s16 left_thrust; /* frames the jet still burns */
            /* 0x396 */ s16 fuel;        /* 3000: full; below 300 it smokes, at 0 it carries nobody */
            /* 0x398 */ s16 right_thrust;
        } vehicle;
        struct
        {
            /* 0x388 */ u8 pad_388[12];
            /* 0x394 */ s16 frames;       /* it has flown; the scripts count it */
            /* 0x396 */ s16 trail_length; /* the tail's, in steps of trail_position */
            /* 0x398 */ s16 trail_pieces; /* that fade out behind the tail, up to 10 */
            /* 0x39A */ s16 trail_flags;  /* TRAIL_PIECES: it has those pieces ... */
            /* 0x39C */ s32 blocked;      /* 1: a wall or an entity stands between the shooter and it */
            /* 0x3A0 */ s32 flight_time;  /* frames until it ends; 0: 20 (the script defshot) */
            /* 0x3A4 */ s32 emitter;      /* of the sprites that follow it */
            /* 0x3A8 */ s32 speed;        /* its weapon's */
        } shot;
        struct
        { /* a shot of a flame thrower (WEAPON_FLAME, WEAPON_ENEMY_FLAME) */
            /* 0x388 */ u8 pad_388[12];
            /* 0x394 */ s16 frames_left; /* it burns; it gets darker with them */
            /* 0x396 */ u8 pad_396[2];
            /* 0x398 */ s16 only_seen; /* 1: it touches nobody (the script flames) */
            /* 0x39A */ s16 size;      /* of its sprite */
        } flame;
        struct
        {
            /* 0x388 */ u8 pad_388[28];
            /* 0x3A4 */ s32 hostile; /* 1: an enemy shot it: what hatches goes for the player */
        } egg;
        struct
        {
            /* 0x388 */ u8 pad_388[12];
            /* 0x394 */ s16 number;       /* which item it is (func_800949C0) */
            /* 0x396 */ s16 number_given; /* 3: `number` says it; else its model's name does */
            /* 0x398 */ s16 ammunition;
            /* 0x39A */ s16 options; /* ITEM_STAYS ... */
        } item;
        struct
        { /* the jet of func_80089ACC, when it dies down (the script STMUP) */
            /* 0x388 */ u8 pad_388[28];
            /* 0x3A4 */ s32 pieces_left, pieces_full; /* how many of its quads are left, and how many it had */
        } steam;
        struct
        { /* what the camera watches */
            /* 0x388 */ u8 pad_388[20];
            /* 0x39C */ s32 turn_part,
                move_part; /* the camera turns and moves by 1 / this of what is left each frame; 0: at once */
        } watched;
        struct
        {
            /* 0x388 */ u8 pad_388[20];
            /* 0x39C */ s32 height; /* it keeps to it (`behaviour` 0x100000) */
        } hovering;
        struct
        {
            /* 0x388 */ u8 pad_388[20];
            /* 0x39C */ s32 force; /* how hard it presses; below 163 nothing is pushed */
        } press;
    } as;
    /* 0x3AC */ s32 weapon; /* the lowest byte: its kind */
    /* 0x3B0 */ u8 pad_3B0[52];
    /* 0x3E4 */ s16 health; /* the HUD's health bar */
    /* 0x3E6 */ s16 contact_damage;
    /* 0x3E8 */ s16 unused_attribute_12; /* nothing reads it */
    /* 0x3EA */ s16
        arrival_flag; /* AT_ARRIVAL_FLAG: the level's flag that is set when it has appeared (the script tportin) */
    /* 0x3EC */ s16 death_flag; /* the level's flag its death sets */
    /* 0x3EE */ s16 group;      /* AT_GROUP */
    /* 0x3F0 */ s32 effects;    /* four sprite records, a byte each */
    /* 0x3F4 */ s32 attach_argument;
    /* 0x3F8 */ VECTOR
    script_vectors[2]; /* the scripts': func_800959F4 turns [1] into [0], a press keeps its two sides here,
					   others where they are going */
    /* 0x418 */ u8 pad_418[32];
    /* 0x438 */ VECTOR ridden_position; /* of what it rides, last frame */
    /* 0x448 */ SVECTOR ride_offset;    /* its place on it */
    /* 0x450 */ SVECTOR ridden_rotation;
    /* 0x458 */ struct PlayerEntity *ridden;
    /* 0x45C */ struct EntityTexture *textures; /* the textures it holds by name (draw.c) */
    /* 0x460 */ struct EntitySound *sounds;     /* the sounds the entity plays (draw.c) */
    /* 0x464 */ s32
        water_height; /* of the water it stands in, when water_height_given is not 0; else surface_height counts */
    /* 0x468 */ s16 first_shift_u,
        first_shift_v; /* what the scripts add to the texture coordinates of the faces marked for it: */
    /* 0x46C */ s16 second_shift_u, second_shift_v; /* eyes that blink, lips that move */
    /* 0x470 */ s16 dead;                           /* set by func_8003E09C on the entity and everything below it */
    /* 0x472 */ u8 pad_472[4];
    /* 0x476 */ s16 whole_frames; /* no blending between frames */
    /* 0x478 */ s16 face_shown;   /* shown_face is drawn in place of the model */
    /* 0x47A */ s16 on_joint;     /* it hangs on a joint of its parent, which sets its matrix */
    /* 0x47C */ s16 passable; /* not 0: others go through it (func_80059824); scripts set it, and func_80050AEC to -1 */
    /* 0x47E */ s16 on_screen;  /* it was drawn this frame */
    /* 0x480 */ s16 rotate_xyz; /* the order of its rotations: x, y, z in place of y, x, z */
    /* 0x482 */ s16 culled;     /* not drawn; bit 0: only this frame */
    /* 0x484 */ s16 hidden;
    /* 0x486 */ s16 ride_frozen;        /* what it rides does not carry it */
    /* 0x488 */ s16 in_view_space;      /* its position is relative to the view */
    /* 0x48A */ s16 water_height_given; /* nothing sets it to anything but 0 */
    /* 0x48C */ s16 step_sound;
    /* 0x48E */ u8 pad_48E[2];
} PlayerEntity; /* size 0x4E8 */

/* Where the camera stands from the player (func_80060B78). */
typedef struct CameraMode
{
    /* 0x00 */ s32 pitch;   /* how far up it stands: an angle */
    /* 0x04 */ s32 heading; /* from the player's own */
    /* 0x08 */ s32 height;
    /* 0x0C */ s32 distance;
} CameraMode; /* size 0x4 */

/* The game's state block (allocated at start-up, reached through D_800CDC9C; 1256 bytes). */
typedef struct GameState
{
    /* 0x00 */ ScriptOwner scripts;
    /* 0x14 */ VECTOR view_position; /* the point the world is drawn from */
    /* 0x24 */ VECTOR view_scale;
    /* 0x34 */ SVECTOR camera_distance;              /* how far out the camera stands now; it approaches D_801F20A0 */
    /* 0x3C */ SVECTOR view_rotation;                /* vy: the rotation the sound direction follows (func_80086AAC) */
    /* 0x44 */ struct PlayerEntity *entities;        /* those without a parent */
    /* 0x48 */ struct PlayerEntity *active_entities; /* all entities; the ambient mix walks them (sound.c) */
    /* 0x4C */ u8 pad_04C[4];
    /* 0x50 */ struct ScriptObject *objects;
    /* 0x54 */ struct PlayerEntity *player;
    /* 0x58 */ struct PlayerEntity *camera; /* the camera's entity */
    /* 0x5C */ u8 pad_05C[4];
    /* 0x60 */ s32 frames;
    /* 0x64 */ s32
        faces_drawn; /* in this frame: main.c sets it to 0, the mesh functions (mesh.c) and func_8006B7A0 add theirs */
    /* 0x68 */ u8 pad_068[4];
    /* 0x6C */ s16 eggs_out;  /* those the player as a chicken has laid, until they hatch or break (func_8008FAAC) */
    /* 0x6E */ s16 map_shown; /* the level whose map is open, from 1; 0: none (func_80092DF0, func_80092D44) */
    /* 0x70 */ s32 left_x, left_y; /* the analog sticks, -127..127 (pad.c) */
    /* 0x78 */ s32 right_x, right_y;
    /* 0x80 */ u8 pad_080[4];
    /* 0x84 */ s32 unused_level_started; /* func_80055908 sets it to 1; nothing reads it */
    /* 0x88 */ s32 debug_every_frame;    /* not 0: func_8009B3A0 in every round of main's loop; nothing sets it */
    /* 0x8C */ u8 pad_08C[4];
    /* 0x90 */ s32 mode;             /* how the player moves (MODE_FOOT ...) */
    /* 0x94 */ s32 frame_step_limit; /* the fastest the player's animation may run, forwards and backwards */
    /* 0x98 */ s32 entities_drawn, levels_drawn; /* 1 from the script GLOBAL: func_8004FE88 and func_8006B7A0 draw */
    /* 0xA0 */ s32
        unused_level_bounds; /* 1 from a level's record of its bounds until func_8006B7A0 has drawn; nothing reads it */
    /* 0xA4 */ s32 draw_distance;
    /* 0xA8 */ s32 cell_distance; /* 7000 more: how far the level's cells are read */
    /* 0xAC */ u8 pad_0AC[8];
    /* 0xB4 */ VECTOR start_position; /* the middle of a cell of the last level read */
    /* 0xC4 */ u8 pad_0C4[4];
    /* 0xC8 */ SVECTOR light_direction[3]; /* the three light directions, before the view rotation */
    /* 0xE0 */ MATRIX light_colour;
    /* 0x100 */ u8 pad_100[12];
    /* 0x10C */ s16 jointed_faces_drawn,
        solid_models_drawn;             /* 1 from the script GLOBAL: the faces of models with joints
				   (func_8004FE88) and of those without (func_80085AE4) are drawn */
    /* 0x110 */ VECTOR caller_position; /* where the entity is that last called everybody (func_80065DB0) */
    /* 0x120 */ s16 hud_mode;           /* written by func_8008B404 (weapons.c); nothing reads it */
    /* 0x122 */ s16 error_flag;
    /* 0x124 */ s16 player_shadow_shown; /* 0 while water stands above the floor below the player (func_8004E4F4) */
    /* 0x126 */ u8 pad_126[4];
    /* 0x12A */ s16 touch_events_off; /* not 0: what the player touches or mounts is not told; nothing sets it */
    /* 0x12C */ s16 background_red, background_green, background_blue;
    /* 0x132 */ s16 vram_clear_on_free; /* set: func_8003D4CC clears the video memory it gives back (draw.c) */
    /* 0x134 */ s16 sky;                /* 0: no sky dome */
    /* 0x136 */ s16 sky_top_red, sky_top_green, sky_top_blue;
    /* 0x13C */ s16 sky_half_transparent, sky_blend;    /* how the sky dome is drawn, */
    /* 0x140 */ s16 sky_scroll_shift;                   /* how slowly its texture moves, */
    /* 0x142 */ s16 sky_dome_shown;                     /* and whether there is one (func_800A2C3C) */
    /* 0x144 */ s16 cover_red, cover_green, cover_blue; /* a colour over the whole picture (func_800A2F14), */
    /* 0x14A */ s16 cover_blend, cover_shown; /* the blending that is set behind it, and whether it is shown */
    /* 0x14E */ s16 camera_under_water;       /* set by func_800A4F2C: the faces of the level waver (func_8007DAE8) */
    /* 0x150 */ u8 pad_150[4];
    /* 0x154 */ s16 unused_level_value, unused_level_value_2; /* two records of the level's file; nothing reads them */
    /* 0x158 */ u8 pad_158[2];
    /* 0x15A */ s16 cover_hidden;            /* set: the colour over the picture is not drawn */
    /* 0x15C */ s16 babes_freed, babes_left; /* func_80056410 */
    /* 0x160 */ s16 enemies_killed, enemies_left;
    /* 0x164 */ s16
        menu_active; /* a menu, the map or a level's title is open: both pads drive player 1, and the sounds and
				   effects of the game wait */
    /* 0x166 */ s16 quiet_flag;
    /* 0x168 */ s32 continues; /* how often the game may still go on after the last life */
    /* 0x16C */ u8 pad_16C[2];
    /* 0x16E */ s16 title_level;        /* TITLE_LEVEL ... */
    /* 0x170 */ s32 ticks;              /* game ticks: spawn times count in them */
    /* 0x174 */ s16 flash;              /* the strength of a white flash over the picture, 0: none */
    /* 0x176 */ s16 pointers_unchecked; /* func_800639D8 does not test the pointers scripts use */
    /* 0x178 */ s32
        primitive_limit_off; /* not 0: cells are drawn though little room is left for primitives; nothing sets it */
    /* 0x17C */ u8 pad_17C[4];
    /* 0x180 */ s32
        every_cell_drawn; /* not 0: func_8006B7A0 draws every loaded cell around the player, near ones as if they were far,
					   and asks for no new ones; nothing sets it */
    /* 0x184 */ s32 level_number;
    /* 0x188 */ u8 pad_188[12];
    /* 0x194 */ s32 level_changes_on; /* 1 from main: levels are loaded and given back on the way (func_80038A18) */
    /* 0x198 */ u8 pad_198[40];
    /* 0x1C0 */ s32 background, last_background; /* numbers of the pictures behind the level */
    /* 0x1C8 */ s32 unused_level_word;           /* func_80055908 sets it to 0; nothing reads it */
    /* 0x1CC */ u8 pad_1CC[20];
    /* 0x1E0 */ s32 backdrop_column; /* added to the column the picture behind the level starts with; nothing sets it */
    /* 0x1E4 */ s32
        view_slope; /* 260 from the script GLOBAL: cells farther to the side than this * depth / 256 are not seen */
    /* 0x1E8 */ u8 pad_1E8[4];
    /* 0x1EC */ s32
        edge_return_off; /* not 0: at an edge the player is not put back to its safe place; nothing sets it */
    /* 0x1F0 */ VECTOR restart_position; /* where the player starts again */
    /* 0x200 */ u8 pad_200[32];
    /* 0x220 */ s32 start_headings[3];
    /* 0x22C */ u8 pad_22C[8];
    /* 0x234 */ s32 wave_height; /* of the levels' water (func_8006F5A8) */
    /* 0x238 */ u8 pad_238[4];
    /* 0x23C */ s32 sound_fade_distance; /* the distance at which a sound fades out; 3800 when 0 (func_80077DA0) */
    /* 0x240 */ u8 pad_240[20];
    /* 0x254 */ s32
        unused_face_limit; /* 6000 from the script GLOBAL; func_80085AE4 sets it higher for a while; nothing reads it */
    /* 0x258 */ s32 sound_mix_off; /* not 0: func_8006B7A0 does not run func_800779DC */
    /* 0x25C */ u8 pad_25C[4];
    /* 0x260 */ s32
        next_level; /* the level to go to next, -1: none, -2: the front end, -3: the front end, the game is won,
				   -4: this level again; 999: the front end runs already */
    /* 0x264 */ u8 pad_264[44];
    /* 0x290 */ s32 near_range; /* a source nearer than this is at its loudest */
    /* 0x294 */ s32 far_range;  /* a source farther than this is not heard */
    /* 0x298 */ s32 falloff;    /* 100 / this is one source's loudest */
    /* 0x29C */ u8 pad_29C[24];
    /* 0x2B4 */ s32 history_now; /* the pad's buttons, kept for the next frame */
    /* 0x2B8 */ s32 history_previous;
    /* 0x2BC */ s32 history_hold;
    /* 0x2C0 */ u8 pad_2C0[16];
    /* 0x2D0 */ s32 flying_allowed; /* not 0: both second shoulder buttons lift the player; nothing sets it */
    /* 0x2D4 */ u8 pad_2D4[12];
    /* 0x2E0 */ s32
        next_level_joins;            /* 1: the next level is loaded beside this one, which stays (dialogue line 1000) */
    /* 0x2E4 */ s32 level_to_unload; /* -1: none (func_80038A18) */
    /* 0x2E8 */ u8 pad_2E8[4];
    /* 0x2EC */ s32 wanted_red, wanted_green, wanted_blue; /* what func_8003A5F0 moves the background to */
    /* 0x2F8 */ s32 wanted_distance;                       /* and draw_distance */
    /* 0x2FC */ s32 backdrop_brightness, wanted_brightness;
    /* 0x304 */ u8 pad_304[4];
    /* 0x308 */ s32 debug_sound_mix;  /* not 0: func_8009B3A0 in every func_800779DC; nothing sets it */
    /* 0x30C */ s32 distance_step;    /* what draw_distance changes by in a frame on its way to wanted_distance */
    /* 0x310 */ s32 level_file_ready; /* 1: the .NMC file of the level asked for last is read */
    /* 0x314 */ u8 pad_314[4];
    /* 0x318 */ s32 both_levels_kept; /* not 0: of two loaded levels none is given back (script EPODROP) */
    /* 0x31C */ s32
        safe_return_off; /* not 0: an entity outside the levels is not put back to its safe place (scripts BROBOT, VORTEXO) */
    /* 0x320 */ s32 test_entities; /* set: everything spawns, driven by the script SPNTEST */
    /* 0x324 */ u8 pad_324[4];
    /* 0x328 */ s32
        player_locked; /* the player's pad is ignored; while it is set the read queue also waits for a busy drive */
    struct
    {
        /* 0x32C */ s32 x, y, z;
        /* 0x338 */ s32 used;
    } safe_places[16];                   /* where the player last stood (func_80040A68) */
    /* 0x42C */ s32 safe_place;          /* the next to write */
    /* 0x430 */ u8 babes[64];            /* 1: freed; by number */
    /* 0x470 */ s32 spawn_flags_ignored; /* not 0: spawns do not wait for the level flag they name; nothing sets it */
    /* 0x474 */ s32
        level_over; /* 1: the level is left or the game is over: nothing hurts the player, no fall kills it */
    /* 0x478 */ s32 fall_forgiven; /* 1: the height of this fall does not count (func_80046828) */
    /* 0x47C */ u8 pad_47C[4];
    /* 0x480 */ s32
        player_undressed; /* 1: Blasto wears the model BLASNUD, as the script BABEDOR gives it for all babes */
    /* 0x484 */ s32 camera_above_water;
    /* 0x488 */ struct LevelNode *level; /* the one the player is in */
    /* 0x48C */ s32 debug_flags;         /* 8: func_8009B3A0 when func_80058A8C gets no level; nothing sets them */
    /* 0x490 */ s32 edge_stopping;       /* EDGES_NEVER_STOP ... */
    /* 0x494 */ CameraMode wanted_camera;
    /* 0x4A4 */ CameraMode camera_mode;
    /* 0x4B4 */ s32 camera_speeds[4]; /* how fast it follows (func_80060CE8) */
    /* 0x4C4 */ s32
        camera_takes_heading; /* not 0: the camera takes the heading of the one it watches, not the aim's; nothing sets it */
    /* 0x4C8 */ s32 unused_start_value, unused_start_value_2, unused_start_value_3,
        unused_start_value_4; /* set by func_8004A4A0;
					   nothing reads them */
    /* 0x4D8 */ s32
        camera_return_on; /* 2 from func_8004A4A0: a camera that stays at the same wall goes back to its safe place */
    /* 0x4DC */ u8 pad_4DC[2];
    /* 0x4DE */ s16 contact_damage_on;
    /* 0x4E0 */ s16
        player_invulnerable; /* not 0: nothing hurts the player (2 from the scripts); 1 also turns music channel 5 on */
    /* 0x4E2 */ s16 lives;   /* shown by the HUD when not negative */
    /* 0x4E4 */ s16 second_meter_value; /* the HUD's second meter */
    /* 0x4E6 */ u8 pad_4E6[2];
} GameState; /* size 0x2C */

/* The buttons of a pad, as one word. */
typedef struct PadWord
{
    /* 0x00 */ s32 buttons;
} PadWord; /* size 0x10 */

/* A coloured face as it stands in the level: a LevelFace up to its colours, 44 bytes long. */
typedef struct ColouredFace
{
    /* 0x00 */ s16 normal_x, normal_y, normal_z;
    /* 0x06 */ s16 plane_distance;
    /* 0x08 */ s16 x0, y0, z0;
    /* 0x0E */ s16 ground;
    /* 0x10 */ s16 x1, y1, z1;
    /* 0x16 */ u16 tag;
    /* 0x18 */ s16 x2, y2, z2;
    /* 0x1E */ u16 farther_back;
    /* 0x20 */ CVECTOR colours[3];
} ColouredFace; /* size 0x64 */

/* A point of a character that is not the origin: the muzzle and the like. */
typedef struct ClassSocket
{
    /* 0x00 */ s32 x, y, z;
    /* 0x0C */ s32 weapon; /* what is fired from it */
} ClassSocket;             /* size 0x4 */

/* What all entities of a kind share, set by the script CHARDEF (func_8007B818; 81 records of 100 bytes). */
typedef struct EntityClass
{
    /* 0x00 */ char name[8];
    /* 0x08 */ ClassSocket sockets[2];
    /* 0x28 */ s16 markers[8]; /* frames of its animations */
    /* 0x38 */ s16 width, height, ray_radius;
    /* 0x3E */ char pad_3E[2];
    /* 0x40 */ SVECTOR damping;    /* 4096: it stops at once */
    /* 0x48 */ s16 animation_rate; /* 256: one frame a tick */
    /* 0x4A */ s16 animation_flags;
    /* 0x4C */ s16 health;
    /* 0x4E */ s16 contact_damage;
    /* 0x50 */ s16 shot_damage;  /* ; 0: its weapon's */
    /* 0x52 */ s16 active_range; /* farther from the player and from home it goes away */
    /* 0x54 */ s16 sight_range, near_range;
#ifdef PLATFORM_PC
    /* One word, as GCC lays it out: MSVC would start a u32 bit-field after the bytes in a new word and
       make the record 0x68 bytes. */
    u32 shot_frames : 8;
    u32 gravity : 8;
#else
    /* 0x58 */ u8 shot_frames; /* how long its shots fly to their target; 0: 100 */
    /* 0x59 */ u8 gravity;
#endif
    u32 clips_start : 11; /* where its AnimationClips start in D_801F28E0 */
    u32 marker_count : 5;
    /* 0x5C */ s16 sight_angle; /* how far to each side it sees; 4096: all around */
    u32 parts_start : 11;       /* where its ClassParts start there */
    u32 markers_start : 11;     /* where its AnimationMarkers start there */
    u32 clip_count : 6;
    u32 part_count : 4;
} EntityClass; /* size 0x4 */
#ifdef PLATFORM_PC
typedef char EntityClass_size_check[sizeof(EntityClass) == 0x64 ? 1 : -1];
#endif

/* A frame of an animation at which something happens; the lists of all classes lie in one array
   (D_801F28E0). */
typedef struct AnimationMarker
{
    /* 0x00 */ s16 frame;
    /* 0x02 */ s16 parameter;
} AnimationMarker; /* size 0x4 */

/* Where an animation of a class lies among its model's frames. */
typedef struct AnimationClip
{
    u32 number : 8;
    s32 first : 12; /* frames, from 1 */
    s32 last : 12;
} AnimationClip; /* size 0x28 */

/* The classes' records of animations stand in one array (D_801F28E0, main.c; 1050 of them); a ClassPart
   takes two. */
typedef union AnimationRecord
{
    /* 0x00 */ AnimationClip clip;
    /* 0x00 */ AnimationMarker marker;
} AnimationRecord; /* size 0x28 */

/* A picture of a level's map: what turns a place on it into one in the level. */
typedef struct MapPicture
{
    /* 0x00 */ s32 unused_mark;       /* 666 in the file */
    /* 0x04 */ s32 level;             /* its number */
    /* 0x08 */ s32 scale_x, offset_x; /* 1.0 = 4096 */
    /* 0x10 */ s32 scale_z, offset_z;
    /* 0x18 */ s32 flags; /* bit 0: x and z change places; all: the picture's quarter turns */
    /* 0x1C */ char pad_1C[12];
} MapPicture; /* size 0x10 */

/* What a weapon does (40 bytes). */
typedef struct Weapon
{
    /* 0x00 */ s16 full_charge; /* frames the button is held until the shot goes off */
    /* 0x02 */ s16 speed;       /* of its shots; also how far ahead a target is looked for */
    /* 0x04 */ u8 ammunition;   /* what picking it up gives */
    /* 0x05 */ u8 charge_step;
    /* 0x06 */ u8 pause;           /* frames between two shots */
    /* 0x07 */ u8 muzzle_distance; /* how far in front of the gun's joint a shot starts */
    /* 0x08 */ s32 sound_bank;     /* the name of the bank its sound lies in */
    /* 0x0C */ u16 shot_sound;     /* NO_SOUND, CLASS_SOUND */
    /* 0x0E */ s16 hit_sound;
    /* 0x10 */ s16 select_sound;
    /* 0x12 */ s16 unused_sound;  /* 256, as the other two have it for none */
    /* 0x14 */ s16 damage;        /* of a hit */
    /* 0x16 */ s16 unused_number; /* 0 */
    /* 0x18 */ char *model;       /* 0: none */
    /* 0x1C */ char *script;
    /* 0x20 */ s32 shot_flags;     /* SHOT_SEEKS ... */
    /* 0x24 */ s16 texture;        /* the gun's (func_8008BAC8) */
    /* 0x26 */ s16 unused_texture; /* 0 with a texture, else -1 */
} Weapon;                          /* size 0x8 */

/* A place where the player stood with at most one side at a wall (D_801F7260): where func_8005B73C takes a stuck player back to. */
typedef struct Breadcrumb
{
    /* 0x00 */ s32 x, y, z;
    /* 0x0C */ s32 heading;
} Breadcrumb; /* size 0x0 */

/* Only what lies between these two y is drawn, relative to what is drawn (func_80085AE4); low, the smaller, is the upper
   end (y grows downwards); low == high: all of it. */
typedef struct ClipHeights
{
    /* 0x00 */ s32 low, high;
} ClipHeights; /* size 0x0 */

#define GP_AGAIN 1 /* the script stops, and this instruction runs again in the next frame */
#define GP_NEXT  2 /* go on with the next instruction */
#define GP_WAIT  3 /* the script stops, and goes on with the next instruction in the next frame */

#define ARGUMENT_NUMBER       1
#define ARGUMENT_SHORT        2 /* a short variable, or (negative) a value on the stack */
#define ARGUMENT_INT          3 /* the same with an int */
#define ARGUMENT_PLACE        4 /* in the script, counted from here */
#define ARGUMENT_NAME         5 /* 8 characters */
#define ARGUMENT_NUMBER_2     6 /* taken as ARGUMENT_NUMBER */
#define ARGUMENT_TEXT         7 /* 16 characters */
#define ARGUMENT_COMMON_PLACE 8 /* in the common section */

#define EVENT_HIT             5
#define EVENT_FLOOR           6 /* it stands on something (or met a ceiling), or something stands on it */
#define EVENT_WALL            7 /* it met something at its side, or something met it */
#define EVENT_TOUCHED         10
#define EVENT_SEES            11 /* 11 to 27: the senses */
#define EVENT_NEAR            12
#define EVENT_PLAYER_NEAR     13
#define EVENT_LEDGE           14
#define EVENT_TURNED          15
#define EVENT_AIMED           16
#define EVENT_LOOKED          17
#define EVENT_IN_WATER        18
#define EVENT_UNDER_WATER     19 /* the player, in every frame */
#define EVENT_SEES_NOT        20
#define EVENT_NOT_NEAR        21
#define EVENT_PLAYER_NOT_NEAR 22
#define EVENT_NO_LEDGE        23
#define EVENT_TURNS           24
#define EVENT_AIMS            25
#define EVENT_LOOKS           26
#define EVENT_OUT_OF_WATER    27
#define EVENT_AT_SURFACE      28 /* the player, in every frame, or out of the water */
#define EVENT_TOO_FAR         29 /* from the player and its home */
#define EVENT_STRONG_SHOT     36 /* the player: a shot of an enemy that does 672 damage */
#define EVENT_LEVEL_ENTERED   2  /* the player stands on its ground now */
#define EVENT_LEVEL_LEFT      3  /* and no longer */

#define AMFX 0x78666D61 /* "amfx" */ /* these three are in every level */

#define BL01 0x31306C62 /* "bl01" */

#define SOUND_STOPPING 1   /* EntitySound.flags: it fades out; its volume does not follow the distance any more */
#define SOUND_DOPPLER  666 /* EntitySound.tag of the sounds that func_800780B8 bends */

#define STEP_LEFT    256
#define STEP_RIGHT   512
#define STEP_LANDING 1024
#define STEP_FALL    1280

#define SHAPE_G3        1
#define SHAPE_GT3       3
#define SHAPE_TWO_SIDED 17 /* a textured triangle seen from both sides */

#define GROUND_KIND    15
#define GROUND_CEILING 5
#define GROUND_DEADLY  7
#define GROUND_EDGE    10 /* the companion and the enemies stop in front of it */
#define GROUND_OPEN    14 /* everything goes through */
#define GROUND_HURTS   15

#define FACE_LETS_SHOTS_THROUGH 0x10
#define FACE_OPEN               0x100 /* rays pass through it */

#define PLANE_LEVEL   1 /* rays up and down can meet it */
#define PLANE_UPRIGHT 2 /* rays to the sides can */

#define HIDDEN_FACE_SIZE 32 /* a face that is only collided with ends in front of the colours */

#define NEVER_AGAIN 0x7FFFFFFF /* a spawn_time that never comes */

#define AT_DISTANCE 31 /* spawned when the player is this near; 0: by its size */

#define cell_step(state) ((state)->word >> 24 & 0xFF)

#define CELL_READY 4 /* it can be drawn */

#define LEVEL_LOADED 1

#define ANIMATION_NEW   -1 /* just chosen */
#define ANIMATION_RUNS  2
#define ANIMATION_ENDED 3 /* at its last frame, or it begins again */

#define FAR_BELOW 16777215 /* a height no level reaches (y grows downwards): surface_height where there is no water */

#define VIEW_SIDE    0  /* from the player's right */
#define VIEW_BEHIND  1  /* the usual one */
#define VIEW_LEFT    2  /* a little from the left */
#define VIEW_AROUND  3  /* it goes round the player */
#define VIEW_EYES    4  /* what the player sees */
#define VIEW_SWIM    5  /* it turns with the player in all directions */
#define VIEW_HELD    6  /* as VIEW_AROUND, and what is watched keeps its heading */
#define VIEW_TURNED  7  /* as it was turned by hand (D_801FB4F8) */
#define VIEW_STAYS_2 8  /* as VIEW_STAYS; only a script could ask for it */
#define VIEW_OTHER   9  /* it follows its `other`, not the player */
#define VIEW_HEAD    10 /* from the height of the player's head */
#define VIEW_STAYS   11 /* it only looks: the player falls or dies */

#define TRAIL_PIECES 1

#define ENTITY_WIDE_SHOTS    12     /* a number from 0 to 3: the shots it aimed wide while it was not on the screen */
#define ENTITY_NO_LEVEL      0x40   /* the level under it is not loaded */
#define ENTITY_NOT_PUT_BACK  0x1000 /* to where it last stood */
#define ENTITY_SHOTS_MISFIRE 0x8000 /* those of the enemies, while the player has it */

#define KIND_PLAYER      1
#define KIND_ENEMY       2
#define KIND_SHOT        4 /* the player's */
#define KIND_ENEMY_SHOT  8
#define KIND_BLAST       0x200  /* it hurts everybody */
#define KIND_HEAVY       0x400  /* it crushes what lies under it */
#define KIND_TARGET      0x800  /* solid, and it can be shot */
#define KIND_SPENT_SHOT  0x1000 /* it has hit */
#define KIND_LIVE_TARGET 0x4000 /* it hurts, and it can be shot */
#define KIND_SOLID       (KIND_TARGET | KIND_HEAVY)
#define KIND_ANY_SHOT    (KIND_SPENT_SHOT | KIND_BLAST | KIND_ENEMY_SHOT | KIND_SHOT)
#define KIND_LIVING      (KIND_LIVE_TARGET | KIND_TARGET | KIND_ENEMY) /* what the player can shoot */

#define TOUCH_ENTITY      1 /* it met another entity; nothing asks */
#define TOUCH_CRUSHED     0x20
#define TOUCH_PAST_X      0x40  /* it stands on that side of what it touches where x is greater */
#define TOUCH_BELOW       0x80  /* it is under what it touches */
#define TOUCH_PAST_Z      0x100 /* as PAST_X */
#define TOUCH_GROUND      0x400 /* it stands on the ground */
#define TOUCH_WALL_AHEAD  0x800
#define TOUCH_WALL_LEFT   0x1000
#define TOUCH_WALL_RIGHT  0x2000
#define TOUCH_WALL_BEHIND 0x4000
#define TOUCH_WALLS       0x7800    /* all four */
#define TOUCH_HURT_NEXT   0x1000000 /* the next frame begins with TOUCH_HURT */

#define ACT_SEE          1        /* does it see the player? */
#define ACT_NEAR         2        /* is the player near, or one of the player's shots? */
#define ACT_PLAYER_NEAR  4        /* is the player near? */
#define ACT_LEDGES       8        /* is it at a ledge, on a slope or on bad ground? */
#define ACT_TURN         0x10     /* the body turns to its target */
#define ACT_AIM          0x20     /* so does the joint it aims with */
#define ACT_LOOK         0x40     /* and the head */
#define ACT_SWIM         0x80     /* is it in the water? */
#define ACT_ANIMATE      0x10000  /* its animation runs, with its shots and sounds */
#define ACT_STAY         0x20000  /* it does not go when it is far away */
#define ACT_HOVER        0x100000 /* at a height (as.hovering) */
#define ACT_TURN_ALL     0x400000 /* the body turns up and down as well */
#define ACT_ANYBODY_NEAR 0x800000 /* as NEAR, enemies too */

#define SENSE_SEES            1 /* the player */
#define SENSE_NEAR            2
#define SENSE_PLAYER_NEAR     4
#define SENSE_LEDGE           8    /* at a ledge or on bad ground */
#define SENSE_TURNED          0x10 /* the body looks at its target */
#define SENSE_AIMED           0x20
#define SENSE_LOOKED          0x40
#define SENSE_IN_WATER        0x80
#define SENSE_SEES_NOT        0x100
#define SENSE_NOT_NEAR        0x200
#define SENSE_PLAYER_NOT_NEAR 0x400
#define SENSE_NO_LEDGE        0x800
#define SENSE_TURNS           0x1000 /* the body turns */
#define SENSE_AIMS            0x2000
#define SENSE_LOOKS           0x4000
#define SENSE_OUT_OF_WATER    0x8000

#define PROBE_WALL      1      /* ahead */
#define PROBE_FLOOR     2      /* and the ceiling */
#define PROBE_ENTITIES  4      /* the function that is given is asked about each */
#define PROBE_RIDE      8      /* what it can ride on */
#define PROBE_KEEP_WALL 0x10   /* the wall it touched last stays (else only the checks that look for one keep it) */
#define PROBE_NEAR      0x80   /* the entities near its way as well as the level's faces */
#define PROBE_SIDES     0x200  /* with PROBE_WALL: its four sides in turn */
#define PROBE_RAY       0x1000 /* a wall along its way, up and down as well, half its ray_radius farther than it moves */

#define MODE_FOOT   0
#define MODE_FOOT_2 1 /* as MODE_FOOT; nothing sets it */
#define MODE_WADE   2 /* in shallow water */
#define MODE_RIDE   3 /* with the jet pack or on the vehicle */
#define MODE_SWIM   4
#define MODE_CLING  5 /* the player hangs on an edge */

#define EDGES_NEVER_STOP   0
#define EDGES_STOP_WALKING 1 /* only with animation 3, the first steps */
#define EDGES_STOP         2

#define PRIMITIVE_AREA ((s32)LOWRAM(0x80010100))

#define WORD(member) (*(u_long *)&(member)) /* four bytes at once: x and y, a colour, u and v */

#define IN_BLOCK(place) (((place) + 1048576) & 16383)

#define BLOCK_CORNER(place) ((((place) + 1048576) & ~16383) - 1048576)

#define WEAPON_LASER           1 /* the Blastomatik */
#define WEAPON_RAPID           2 /* the guns the player finds: 2 to 8, called as their models are */
#define WEAPON_FLAME           3
#define WEAPON_HEAT            4 /* its shots seek up to three targets */
#define WEAPON_INSTA           5
#define WEAPON_FREEZE          6
#define WEAPON_NUKE            7
#define WEAPON_MEGA            8
#define WEAPON_SPEAR           9 /* the enemies' */
#define WEAPON_PHLEGM          10
#define WEAPON_PISTOL          11
#define WEAPON_ENEMY_FLAME     12
#define WEAPON_MEAT_SEEKER     13
#define WEAPON_SMALL_SEEKER    14 /* half as strong */
#define WEAPON_GLOW            15 /* an enemy's, in any colour */
#define WEAPON_FIREBALL        16
#define WEAPON_QUIET_FIREBALL  17 /* the same without a sound */
#define WEAPON_LIGHTNING       18
#define WEAPON_BOLT            19 /* as WEAPON_LIGHTNING, but nearer */
#define WEAPON_PLASMA          20 /* two glows, the second with the colour turned round */
#define WEAPON_PUFF_PISTOL     21 /* as WEAPON_PISTOL, with smoke */
#define WEAPON_EGG             22
#define WEAPON_JELLO           24
#define WEAPON_ENEMY_FIRE_BOMB 25
#define WEAPON_ENEMY_ICE_BOMB  26
#define WEAPON_ENEMY_HEAT      27
#define WEAPON_ENEMY_FREEZE    28
#define WEAPON_HEAT_ONE        29 /* as WEAPON_HEAT with one target */
#define WEAPON_FIRE_BOMB       30 /* what WEAPON_FLAME throws after two quick presses */
#define WEAPON_ICE_BOMB        31 /* and WEAPON_FREEZE */

#define SHOT_SEEKS           1 /* it is turned to a target (func_8008DC60) */
#define SHOT_ENEMYS          0x20
#define SHOT_TAKES_TARGET    0x40  /* the script follows it (func_8008DED0) */
#define SHOT_ALONG_Z         0x80  /* of the joint, not along y */
#define SHOT_TURNED          0x100 /* to its way, as a shot with a model is */
#define SHOT_LONG_SOUND      0x200 /* that lasts from shot to shot */
#define SHOT_NOT_UNDER_WATER 0x400

#define NO_SOUND    256
#define NO_HOME_YET 1234567890 /* home_position.vy: its home is where it stands when it ticks first (func_80041854) */

#define CLASS_SOUND 512 /* shot_sound: the one the class of the shooter gives, and without one the number beside it */

#define RAY_SHOT   1 /* it goes through FACE_LETS_SHOTS_THROUGH */
#define RAY_WALL   3
#define RAY_FLOOR  4 /* and the ceiling */
#define RAY_RIDE   8
#define RAY_WALL_2 16 /* as RAY_WALL; nothing asks for it */
#define RAY_WAY    32 /* everything in the way of what is no shot */

#define VERY_FAR 0x3FFFFFFF /* more than any distance: where a search for the nearest begins */

#define HAZARD_DEADLY_WALL    2
#define HAZARD_HURTING_GROUND 3 /* or wall */

#define TOUCHED_FLAGS       0 /* contact_flags, no face */
#define TOUCHED_FLOOR       1
#define TOUCHED_WALL        2
#define TOUCHED_RIDDEN      3 /* the face it rides on or hangs from */
#define TOUCHED_OTHER_FLOOR 4 /* other_floor_face */

#define DEATH_SQUASHED 2
#define DEATH_PLAIN    4
#define DEATH_FALL     8
#define DEATH_IN_WATER 16 /* after the swimmer's animation 4 */

/* How far a number is from 0. */
#define MAGNITUDE(x) ((x) >= 0 ? (x) : -(x))

/* The game's state: every module declares D_800CDC9C with its own type. */
#define GAME ((GameState *)D_800CDC9C)

#endif /* WORLD_H */
