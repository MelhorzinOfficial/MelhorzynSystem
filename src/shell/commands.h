/* ============================================================================
 * MelhorzynSystem - Shell Commands Header
 * ============================================================================ */

#ifndef COMMANDS_H
#define COMMANDS_H

/* Register all built-in commands */
void commands_register_all(void);

/* Individual command handlers */
void cmd_help(int argc, char* argv[]);
void cmd_clear(int argc, char* argv[]);
void cmd_echo(int argc, char* argv[]);
void cmd_ls(int argc, char* argv[]);
void cmd_cd(int argc, char* argv[]);
void cmd_pwd(int argc, char* argv[]);
void cmd_mkdir(int argc, char* argv[]);
void cmd_touch(int argc, char* argv[]);
void cmd_cat(int argc, char* argv[]);
void cmd_rm(int argc, char* argv[]);
void cmd_mv(int argc, char* argv[]);
void cmd_write(int argc, char* argv[]);
void cmd_sysinfo(int argc, char* argv[]);
void cmd_meminfo(int argc, char* argv[]);
void cmd_uptime(int argc, char* argv[]);
void cmd_date(int argc, char* argv[]);
void cmd_reboot(int argc, char* argv[]);
void cmd_shutdown(int argc, char* argv[]);
void cmd_calc(int argc, char* argv[]);
void cmd_neofetch(int argc, char* argv[]);
void cmd_color(int argc, char* argv[]);
void cmd_whoami(int argc, char* argv[]);
void cmd_hostname(int argc, char* argv[]);
void cmd_version(int argc, char* argv[]);

#endif /* COMMANDS_H */
