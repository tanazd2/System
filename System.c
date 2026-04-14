#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/sysmacros.h>

/* =========================
   HELP
   ========================= */

void print_help(void) {
    printf("System — Unified Shell Utility\n");
    printf("Version 1.0\n\n");

    printf("USAGE\n");
    printf("    System OPTION [ARGUMENTS...]\n\n");

    printf("DESCRIPTION\n");
    printf("    Single executable interface for filesystem, process,\n");
    printf("    package management, networking, git, and runtime control.\n\n");

    printf("FILESYSTEM\n");
    printf("    -a DIRPATH        List all files including dotfiles\n");
    printf("    -l [DIRPATH]      List files in long format\n");
    printf("    -x FILE           Check if file exists\n");
    printf("    -y FILE           Check if file exists and is readable\n");
    printf("    -xx FILE          Check if file exists and is executable\n");
    printf("    -z FILE           Check if file exists and is writable\n\n");

    printf("DEVICE\n");
    printf("    -b MAJOR:MINOR PATH   Create block device\n\n");

    printf("PROCESS\n");
    printf("    -k SIGNAL PID     Send signal to process\n");
    printf("    -p                Show CPU count and kernel configuration\n\n");

    printf("PACKAGE MANAGEMENT\n");
    printf("    -i PACKAGE        Install package via APT\n");
    printf("    -u PACKAGE        Remove package via APT\n");
    printf("    -Sy               Update package lists\n");
    printf("    -Su               Upgrade packages\n");
    printf("    -Syu              Full system upgrade\n");
    printf("    -Ss               Clear package cache\n\n");

    printf("EXECUTION\n");
    printf("    -c COMMAND        Execute command in login shell\n");
    printf("    -n FILE ARGS...   Execute Node.js script\n\n");

    printf("APK\n");
    printf("    -d FILE           Downgrade APK using rish\n\n");

    printf("NODE PACKAGE\n");
    printf("    -g PACKAGE        Install npm package\n\n");

    printf("NETWORK\n");
    printf("    -q URL            Download file using wget\n\n");

    printf("GIT\n");
    printf("    -m MESSAGE        Commit using git\n\n");

    printf("ENVIRONMENT\n");
    printf("    -e KEY=VALUE      Set environment variable\n");
    printf("    -o OPTION         Enable shell option\n\n");

    printf("TEST\n");
    printf("    -t VAL OP VAL     Evaluate condition\n\n");

    printf("SETUP\n");
    printf("    -f                Setup dependencies\n\n");

    printf("MISC\n");
    printf("    -j                Output static message\n\n");

    printf("EXIT STATUS\n");
    printf("    0 success\n");
    printf("    1 failure\n");
}

/* =========================
   EXEC
   ========================= */

void exec_simple(char *prog, char *args[]) {
    if (fork() == 0) {
        execvp(prog, args);
        perror("exec");
        exit(1);
    }
    wait(NULL);
}

void run_node(int argc, char *argv[]) {
    char *args[argc + 2];
    args[0] = "node";
    for (int i = 0; i < argc; i++)
        args[i + 1] = argv[i];
    args[argc + 1] = NULL;
    exec_simple("node", args);
}

/* =========================
   FILES
   ========================= */

void list_dir(const char *path, int longfmt) {
    DIR *d = opendir(path);
    if (!d) { perror("opendir"); return; }

    struct dirent *e;
    while ((e = readdir(d))) {
        if (!longfmt) {
            printf("%s\n", e->d_name);
        } else {
            char full[1024];
            struct stat st;
            snprintf(full, sizeof(full), "%s/%s", path, e->d_name);
            if (stat(full, &st) == 0) {
                printf("%c%c%c %ld %s\n",
                    (st.st_mode & S_IRUSR)?'r':'-',
                    (st.st_mode & S_IWUSR)?'w':'-',
                    (st.st_mode & S_IXUSR)?'x':'-',
                    st.st_size,
                    e->d_name
                );
            }
        }
    }
    closedir(d);
}

void check(const char *f, int mode) {
    printf("%s\n", access(f, mode)==0 ? "yes":"no");
}

/* =========================
   MAIN
   ========================= */

int main(int argc, char *argv[]) {

    if (argc == 1) {
        print_help();
        return 0;
    }

    char *cmd = argv[1];

    if (!strcmp(cmd,"-a") && argc>=3)
        list_dir(argv[2],0);

    else if (!strcmp(cmd,"-l"))
        list_dir(argc>=3?argv[2]:".",1);

    else if (!strcmp(cmd,"-x") && argc>=3)
        check(argv[2],F_OK);

    else if (!strcmp(cmd,"-y") && argc>=3)
        check(argv[2],R_OK);

    else if (!strcmp(cmd,"-xx") && argc>=3)
        check(argv[2],X_OK);

    else if (!strcmp(cmd,"-z") && argc>=3)
        check(argv[2],W_OK);

    else if (!strcmp(cmd,"-b") && argc>=4) {
        int major_num, minor_num;
        sscanf(argv[2], "%d:%d", &major_num, &minor_num);
        mknod(argv[3], S_IFBLK | 0666, makedev(major_num, minor_num));
    }

    else if (!strcmp(cmd,"-k") && argc>=4)
        kill(atoi(argv[3]), atoi(argv[2]));

    else if (!strcmp(cmd,"-p"))
        exec_simple("sh",(char*[]){"sh","-c","nproc; zcat /proc/config.gz 2>/dev/null || cat /proc/config.gz",NULL});

    else if (!strcmp(cmd,"-i") && argc>=3)
        exec_simple("pkg",(char*[]){"pkg","install",argv[2],NULL});

    else if (!strcmp(cmd,"-u") && argc>=3)
        exec_simple("pkg",(char*[]){"pkg","uninstall",argv[2],NULL});

    else if (!strcmp(cmd,"-Sy"))
        exec_simple("apt-get",(char*[]){"apt-get","update",NULL});

    else if (!strcmp(cmd,"-Su"))
        exec_simple("apt-get",(char*[]){"apt-get","upgrade",NULL});

    else if (!strcmp(cmd,"-Syu"))
        exec_simple("apt-get",(char*[]){"apt-get","full-upgrade",NULL});

    else if (!strcmp(cmd,"-Ss"))
        exec_simple("apt-get",(char*[]){"apt-get","clean",NULL});

    else if (!strcmp(cmd,"-c") && argc>=3)
        exec_simple("sh",(char*[]){"sh","-c",argv[2],NULL});

    else if (!strcmp(cmd,"-n") && argc>=3)
        run_node(argc-2, &argv[2]);

    else if (!strcmp(cmd,"-d") && argc>=3)
        exec_simple("rish",(char*[]){"rish","-c",argv[2],NULL});

    else if (!strcmp(cmd,"-g") && argc>=3)
        exec_simple("npm",(char*[]){"npm","install",argv[2],NULL});

    else if (!strcmp(cmd,"-q") && argc>=3)
        exec_simple("wget",(char*[]){"wget",argv[2],NULL});

    else if (!strcmp(cmd,"-m") && argc>=3)
        exec_simple("git",(char*[]){"git","commit","-m",argv[2],NULL});

    else if (!strcmp(cmd,"-e") && argc>=3)
        putenv(argv[2]);

    else if (!strcmp(cmd,"-o") && argc>=3)
        exec_simple("sh",(char*[]){"sh","-c","set -o",NULL});

    else if (!strcmp(cmd,"-t") && argc>=5)
        printf("%s\n", strcmp(argv[2],argv[4])==0?"true":"false");

    else if (!strcmp(cmd,"-f"))
        printf("Dependency setup not implemented\n");

    else if (!strcmp(cmd,"-j"))
        printf("India Flag, Jug\n");

    else {
        printf("Invalid option\n\n");
        print_help();
    }

    return 0;
}
