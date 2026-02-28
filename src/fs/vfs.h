/* ============================================================================
 * MelhorzynSystem - Virtual File System Header
 * ============================================================================ */

#ifndef VFS_H
#define VFS_H

#include "../../include/melhorzynsystem.h"

/* File system constants */
#define MAX_FILENAME    64
#define MAX_PATH        256
#define MAX_FILES       256
#define MAX_FILE_SIZE   65536   /* 64 KB per file */
#define MAX_DIR_ENTRIES 64

/* File types */
typedef enum {
    FS_FILE         = 0x01,
    FS_DIRECTORY    = 0x02,
    FS_SYMLINK      = 0x04,
    FS_DEVICE       = 0x08
} fs_type_t;

/* File permissions */
typedef enum {
    FS_READ     = 0x01,
    FS_WRITE    = 0x02,
    FS_EXECUTE  = 0x04
} fs_perm_t;

/* File node structure */
typedef struct fs_node {
    char            name[MAX_FILENAME];
    fs_type_t       type;
    uint32_t        permissions;
    uint32_t        size;
    uint32_t        created;        /* Timestamp (ticks) */
    uint32_t        modified;       /* Timestamp (ticks) */
    uint8_t*        data;           /* File data (for regular files) */
    struct fs_node* parent;         /* Parent directory */
    struct fs_node* children;       /* First child (for directories) */
    struct fs_node* next;           /* Next sibling */
} fs_node_t;

/* Functions */
void        fs_init(void);
fs_node_t*  fs_get_root(void);
fs_node_t*  fs_resolve_path(const char* path);
fs_node_t*  fs_create_file(const char* path, const char* name);
fs_node_t*  fs_create_directory(const char* path, const char* name);
int         fs_write(fs_node_t* node, const uint8_t* data, uint32_t size, uint32_t offset);
int         fs_read(fs_node_t* node, uint8_t* buffer, uint32_t size, uint32_t offset);
int         fs_delete(fs_node_t* node);
int         fs_rename(fs_node_t* node, const char* new_name);
fs_node_t*  fs_find_child(fs_node_t* dir, const char* name);
void        fs_list_directory(fs_node_t* dir);
char*       fs_get_cwd(void);
void        fs_set_cwd(const char* path);
int         fs_change_dir(const char* path);

#endif /* VFS_H */
