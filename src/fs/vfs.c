/* ============================================================================
 * MelhorzynSystem - Virtual File System Implementation
 * RAM-based file system with tree structure
 * ============================================================================ */

#include "vfs.h"
#include "../kernel/memory.h"
#include "../kernel/string.h"
#include "../kernel/vga.h"
#include "../kernel/timer.h"

static fs_node_t* root = NULL;
static char current_working_dir[MAX_PATH] = "/";

/* ---- Initialization ---- */

void fs_init(void) {
    /* Create root directory */
    root = (fs_node_t*)kcalloc(1, sizeof(fs_node_t));
    strcpy(root->name, "/");
    root->type = FS_DIRECTORY;
    root->permissions = FS_READ | FS_WRITE | FS_EXECUTE;
    root->parent = NULL;
    root->children = NULL;
    root->next = NULL;
    root->created = timer_get_ticks();
    root->modified = root->created;
    
    /* Create default directories */
    fs_create_directory("/", "home");
    fs_create_directory("/", "bin");
    fs_create_directory("/", "etc");
    fs_create_directory("/", "tmp");
    fs_create_directory("/", "dev");
    fs_create_directory("/home", "user");
    
    /* Create welcome file */
    fs_node_t* welcome = fs_create_file("/home/user", "welcome.txt");
    if (welcome) {
        const char* msg = 
            "╔═══════════════════════════════════════════════╗\n"
            "║     Welcome to MelhorzynSystem v0.1.0         ║\n"
            "║     Codename: Genesis                         ║\n"
            "║                                               ║\n"
            "║     A futuristic operating system             ║\n"
            "║     Type 'help' for available commands         ║\n"
            "╚═══════════════════════════════════════════════╝\n";
        fs_write(welcome, (const uint8_t*)msg, strlen(msg), 0);
    }
    
    /* Create system info file */
    fs_node_t* sysinfo = fs_create_file("/etc", "sysinfo");
    if (sysinfo) {
        const char* info = 
            "OS: MelhorzynSystem\n"
            "Version: 0.1.0\n"
            "Codename: Genesis\n"
            "Architecture: x86 (i386)\n"
            "Kernel: Monolithic\n";
        fs_write(sysinfo, (const uint8_t*)info, strlen(info), 0);
    }
    
    strcpy(current_working_dir, "/home/user");
}

/* ---- Path resolution ---- */

fs_node_t* fs_get_root(void) {
    return root;
}

fs_node_t* fs_resolve_path(const char* path) {
    if (path == NULL || path[0] == '\0') return NULL;
    
    fs_node_t* current;
    char path_copy[MAX_PATH];
    
    /* Absolute vs relative path */
    if (path[0] == '/') {
        current = root;
        if (path[1] == '\0') return root;
        strncpy(path_copy, path + 1, MAX_PATH - 1);
    } else {
        current = fs_resolve_path(current_working_dir);
        if (current == NULL) current = root;
        strncpy(path_copy, path, MAX_PATH - 1);
    }
    path_copy[MAX_PATH - 1] = '\0';
    
    /* Tokenize and traverse */
    char* token = strtok(path_copy, "/");
    while (token != NULL) {
        if (strcmp(token, ".") == 0) {
            /* Current directory - do nothing */
        } else if (strcmp(token, "..") == 0) {
            /* Parent directory */
            if (current->parent != NULL) {
                current = current->parent;
            }
        } else {
            /* Find child */
            fs_node_t* child = fs_find_child(current, token);
            if (child == NULL) return NULL;
            current = child;
        }
        token = strtok(NULL, "/");
    }
    
    return current;
}

/* ---- File/Directory creation ---- */

fs_node_t* fs_create_file(const char* path, const char* name) {
    fs_node_t* parent = fs_resolve_path(path);
    if (parent == NULL || parent->type != FS_DIRECTORY) return NULL;
    
    /* Check if already exists */
    if (fs_find_child(parent, name) != NULL) return NULL;
    
    /* Allocate new node */
    fs_node_t* node = (fs_node_t*)kcalloc(1, sizeof(fs_node_t));
    if (node == NULL) return NULL;
    
    strncpy(node->name, name, MAX_FILENAME - 1);
    node->type = FS_FILE;
    node->permissions = FS_READ | FS_WRITE;
    node->size = 0;
    node->data = NULL;
    node->parent = parent;
    node->children = NULL;
    node->created = timer_get_ticks();
    node->modified = node->created;
    
    /* Add to parent's children list */
    node->next = parent->children;
    parent->children = node;
    parent->modified = timer_get_ticks();
    
    return node;
}

fs_node_t* fs_create_directory(const char* path, const char* name) {
    fs_node_t* parent = fs_resolve_path(path);
    if (parent == NULL || parent->type != FS_DIRECTORY) return NULL;
    
    if (fs_find_child(parent, name) != NULL) return NULL;
    
    fs_node_t* node = (fs_node_t*)kcalloc(1, sizeof(fs_node_t));
    if (node == NULL) return NULL;
    
    strncpy(node->name, name, MAX_FILENAME - 1);
    node->type = FS_DIRECTORY;
    node->permissions = FS_READ | FS_WRITE | FS_EXECUTE;
    node->size = 0;
    node->data = NULL;
    node->parent = parent;
    node->children = NULL;
    node->created = timer_get_ticks();
    node->modified = node->created;
    
    node->next = parent->children;
    parent->children = node;
    parent->modified = timer_get_ticks();
    
    return node;
}

/* ---- File I/O ---- */

int fs_write(fs_node_t* node, const uint8_t* data, uint32_t size, uint32_t offset) {
    if (node == NULL || node->type != FS_FILE) return -1;
    
    uint32_t new_size = offset + size;
    if (new_size > MAX_FILE_SIZE) return -1;
    
    /* Allocate or reallocate data buffer */
    if (node->data == NULL) {
        node->data = (uint8_t*)kmalloc(new_size);
        if (node->data == NULL) return -1;
        memset(node->data, 0, new_size);
    } else if (new_size > node->size) {
        uint8_t* new_data = (uint8_t*)kmalloc(new_size);
        if (new_data == NULL) return -1;
        memset(new_data, 0, new_size);
        memcpy(new_data, node->data, node->size);
        kfree(node->data);
        node->data = new_data;
    }
    
    memcpy(node->data + offset, data, size);
    if (new_size > node->size) {
        node->size = new_size;
    }
    node->modified = timer_get_ticks();
    
    return (int)size;
}

int fs_read(fs_node_t* node, uint8_t* buffer, uint32_t size, uint32_t offset) {
    if (node == NULL || node->type != FS_FILE) return -1;
    if (node->data == NULL || offset >= node->size) return 0;
    
    uint32_t available = node->size - offset;
    uint32_t to_read = (size < available) ? size : available;
    
    memcpy(buffer, node->data + offset, to_read);
    return (int)to_read;
}

/* ---- File operations ---- */

int fs_delete(fs_node_t* node) {
    if (node == NULL || node == root) return -1;
    
    /* If directory, must be empty */
    if (node->type == FS_DIRECTORY && node->children != NULL) return -1;
    
    /* Remove from parent's children list */
    fs_node_t* parent = node->parent;
    if (parent != NULL) {
        if (parent->children == node) {
            parent->children = node->next;
        } else {
            fs_node_t* prev = parent->children;
            while (prev != NULL && prev->next != node) {
                prev = prev->next;
            }
            if (prev != NULL) {
                prev->next = node->next;
            }
        }
    }
    
    /* Free data */
    if (node->data != NULL) {
        kfree(node->data);
    }
    kfree(node);
    
    return 0;
}

int fs_rename(fs_node_t* node, const char* new_name) {
    if (node == NULL || new_name == NULL) return -1;
    strncpy(node->name, new_name, MAX_FILENAME - 1);
    node->modified = timer_get_ticks();
    return 0;
}

/* ---- Directory operations ---- */

fs_node_t* fs_find_child(fs_node_t* dir, const char* name) {
    if (dir == NULL || dir->type != FS_DIRECTORY) return NULL;
    
    fs_node_t* child = dir->children;
    while (child != NULL) {
        if (strcmp(child->name, name) == 0) {
            return child;
        }
        child = child->next;
    }
    return NULL;
}

void fs_list_directory(fs_node_t* dir) {
    if (dir == NULL || dir->type != FS_DIRECTORY) {
        vga_put_colored("Not a directory\n", vga_entry_color(VGA_COLOR_LIGHT_RED, VGA_COLOR_BLACK));
        return;
    }
    
    uint8_t dir_color  = vga_entry_color(VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    uint8_t file_color = vga_entry_color(VGA_COLOR_WHITE, VGA_COLOR_BLACK);
    uint8_t size_color = vga_entry_color(VGA_COLOR_DARK_GREY, VGA_COLOR_BLACK);
    
    int count = 0;
    fs_node_t* child = dir->children;
    
    while (child != NULL) {
        if (child->type == FS_DIRECTORY) {
            vga_put_colored("[DIR]  ", dir_color);
            vga_put_colored(child->name, dir_color);
            vga_puts("/");
        } else {
            vga_put_colored("[FILE] ", file_color);
            vga_put_colored(child->name, file_color);
            
            /* Show file size */
            char buf[16];
            vga_put_colored("  (", size_color);
            utoa(child->size, buf, 10);
            vga_put_colored(buf, size_color);
            vga_put_colored(" bytes)", size_color);
        }
        vga_puts("\n");
        count++;
        child = child->next;
    }
    
    if (count == 0) {
        vga_put_colored("  (empty directory)\n", size_color);
    }
    
    char buf[16];
    vga_put_colored("\nTotal: ", size_color);
    itoa(count, buf, 10);
    vga_put_colored(buf, size_color);
    vga_put_colored(" items\n", size_color);
}

/* ---- Working directory ---- */

char* fs_get_cwd(void) {
    return current_working_dir;
}

void fs_set_cwd(const char* path) {
    strncpy(current_working_dir, path, MAX_PATH - 1);
}

int fs_change_dir(const char* path) {
    if (strcmp(path, "/") == 0) {
        strcpy(current_working_dir, "/");
        return 0;
    }
    
    if (strcmp(path, "..") == 0) {
        fs_node_t* current = fs_resolve_path(current_working_dir);
        if (current != NULL && current->parent != NULL) {
            /* Build parent path */
            if (current->parent == root) {
                strcpy(current_working_dir, "/");
            } else {
                /* Find path to parent - simplified */
                char* last_slash = strrchr(current_working_dir, '/');
                if (last_slash != NULL && last_slash != current_working_dir) {
                    *last_slash = '\0';
                } else {
                    strcpy(current_working_dir, "/");
                }
            }
            return 0;
        }
        return -1;
    }
    
    /* Build full path */
    char new_path[MAX_PATH];
    if (path[0] == '/') {
        strncpy(new_path, path, MAX_PATH - 1);
    } else {
        strncpy(new_path, current_working_dir, MAX_PATH - 1);
        if (strcmp(current_working_dir, "/") != 0) {
            strcat(new_path, "/");
        }
        strcat(new_path, path);
    }
    new_path[MAX_PATH - 1] = '\0';
    
    fs_node_t* target = fs_resolve_path(new_path);
    if (target == NULL || target->type != FS_DIRECTORY) {
        return -1;
    }
    
    strncpy(current_working_dir, new_path, MAX_PATH - 1);
    return 0;
}
