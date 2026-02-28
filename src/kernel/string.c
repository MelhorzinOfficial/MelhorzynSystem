/* ============================================================================
 * MelhorzynSystem - String Utilities Implementation
 * ============================================================================ */

#include "string.h"

/* ---- Memory operations ---- */

void* memset(void* dest, int val, size_t count) {
    uint8_t* d = (uint8_t*)dest;
    for (size_t i = 0; i < count; i++) {
        d[i] = (uint8_t)val;
    }
    return dest;
}

void* memcpy(void* dest, const void* src, size_t count) {
    uint8_t* d = (uint8_t*)dest;
    const uint8_t* s = (const uint8_t*)src;
    for (size_t i = 0; i < count; i++) {
        d[i] = s[i];
    }
    return dest;
}

void* memmove(void* dest, const void* src, size_t count) {
    uint8_t* d = (uint8_t*)dest;
    const uint8_t* s = (const uint8_t*)src;
    if (d < s) {
        for (size_t i = 0; i < count; i++)
            d[i] = s[i];
    } else {
        for (size_t i = count; i > 0; i--)
            d[i-1] = s[i-1];
    }
    return dest;
}

int memcmp(const void* s1, const void* s2, size_t count) {
    const uint8_t* a = (const uint8_t*)s1;
    const uint8_t* b = (const uint8_t*)s2;
    for (size_t i = 0; i < count; i++) {
        if (a[i] != b[i])
            return a[i] - b[i];
    }
    return 0;
}

/* ---- String operations ---- */

size_t strlen(const char* str) {
    size_t len = 0;
    while (str[len]) len++;
    return len;
}

int strcmp(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(unsigned char*)s1 - *(unsigned char*)s2;
}

int strncmp(const char* s1, const char* s2, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if (s1[i] != s2[i])
            return (unsigned char)s1[i] - (unsigned char)s2[i];
        if (s1[i] == '\0')
            return 0;
    }
    return 0;
}

char* strcpy(char* dest, const char* src) {
    char* d = dest;
    while ((*d++ = *src++));
    return dest;
}

char* strncpy(char* dest, const char* src, size_t n) {
    size_t i;
    for (i = 0; i < n && src[i] != '\0'; i++)
        dest[i] = src[i];
    for (; i < n; i++)
        dest[i] = '\0';
    return dest;
}

char* strcat(char* dest, const char* src) {
    char* d = dest + strlen(dest);
    while ((*d++ = *src++));
    return dest;
}

char* strchr(const char* str, int c) {
    while (*str) {
        if (*str == (char)c)
            return (char*)str;
        str++;
    }
    return (c == '\0') ? (char*)str : NULL;
}

char* strrchr(const char* str, int c) {
    const char* last = NULL;
    while (*str) {
        if (*str == (char)c)
            last = str;
        str++;
    }
    return (c == '\0') ? (char*)str : (char*)last;
}

char* strstr(const char* haystack, const char* needle) {
    size_t needle_len = strlen(needle);
    if (needle_len == 0) return (char*)haystack;
    
    while (*haystack) {
        if (strncmp(haystack, needle, needle_len) == 0)
            return (char*)haystack;
        haystack++;
    }
    return NULL;
}

static char* strtok_state = NULL;

char* strtok(char* str, const char* delimiters) {
    if (str != NULL)
        strtok_state = str;
    
    if (strtok_state == NULL)
        return NULL;
    
    /* Skip leading delimiters */
    while (*strtok_state) {
        bool is_delim = false;
        for (const char* d = delimiters; *d; d++) {
            if (*strtok_state == *d) {
                is_delim = true;
                break;
            }
        }
        if (!is_delim) break;
        strtok_state++;
    }
    
    if (*strtok_state == '\0') {
        strtok_state = NULL;
        return NULL;
    }
    
    char* token_start = strtok_state;
    
    /* Find end of token */
    while (*strtok_state) {
        for (const char* d = delimiters; *d; d++) {
            if (*strtok_state == *d) {
                *strtok_state = '\0';
                strtok_state++;
                return token_start;
            }
        }
        strtok_state++;
    }
    
    strtok_state = NULL;
    return token_start;
}

/* ---- Conversion ---- */

int atoi(const char* str) {
    int result = 0;
    int sign = 1;
    
    while (isspace(*str)) str++;
    
    if (*str == '-') { sign = -1; str++; }
    else if (*str == '+') { str++; }
    
    while (isdigit(*str)) {
        result = result * 10 + (*str - '0');
        str++;
    }
    
    return sign * result;
}

void itoa(int value, char* str, int base) {
    char* p = str;
    char* p1, *p2;
    uint32_t ud;
    int divisor = 10;
    
    if (base == 'd' || base == 10) {
        if (value < 0) {
            *p++ = '-';
            str++;
            ud = (uint32_t)(-value);
        } else {
            ud = (uint32_t)value;
        }
        divisor = 10;
    } else if (base == 'x' || base == 16) {
        ud = (uint32_t)value;
        divisor = 16;
    } else if (base == 'o' || base == 8) {
        ud = (uint32_t)value;
        divisor = 8;
    } else if (base == 'b' || base == 2) {
        ud = (uint32_t)value;
        divisor = 2;
    } else {
        ud = (uint32_t)value;
    }
    
    do {
        int remainder = ud % divisor;
        *p++ = (remainder < 10) ? remainder + '0' : remainder - 10 + 'A';
    } while (ud /= divisor);
    
    *p = '\0';
    
    /* Reverse */
    p1 = str;
    p2 = p - 1;
    while (p1 < p2) {
        char tmp = *p1;
        *p1 = *p2;
        *p2 = tmp;
        p1++;
        p2--;
    }
}

void utoa(uint32_t value, char* str, int base) {
    char* p = str;
    char* p1, *p2;
    int divisor = base;
    
    do {
        int remainder = value % divisor;
        *p++ = (remainder < 10) ? remainder + '0' : remainder - 10 + 'A';
    } while (value /= divisor);
    
    *p = '\0';
    
    p1 = str;
    p2 = p - 1;
    while (p1 < p2) {
        char tmp = *p1;
        *p1 = *p2;
        *p2 = tmp;
        p1++;
        p2--;
    }
}

/* ---- Character operations ---- */

int isdigit(int c) { return c >= '0' && c <= '9'; }
int isalpha(int c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
int isalnum(int c) { return isalpha(c) || isdigit(c); }
int isspace(int c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v'; }
int toupper(int c) { return (c >= 'a' && c <= 'z') ? c - 32 : c; }
int tolower(int c) { return (c >= 'A' && c <= 'Z') ? c + 32 : c; }
