#define NOB_IMPLEMENTATION

#include "nob.h"

#define BUILD_FOLDER "build/"
#define SRC_FOLDER   "src/"

int main(int argc, char **argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);
	nob_delete_file("./nob.old");

    if (!nob_mkdir_if_not_exists(BUILD_FOLDER)) return 1;

    Nob_Cmd cmd = {0};

    nob_cc(&cmd);
    nob_cc_flags(&cmd);
	nob_cmd_append(&cmd, "-g");

	nob_cmd_append(&cmd, "-lreadline");
	nob_cmd_append(&cmd, "-fshort-enums");
	nob_cmd_append(&cmd, "-fsanitize=address");
	nob_cmd_append(&cmd, "-fsanitize=undefined");
    nob_cc_output(&cmd, BUILD_FOLDER "jolk");
    nob_cc_inputs(&cmd, SRC_FOLDER "jolk.c");
    nob_cc_inputs(&cmd, SRC_FOLDER "lexer.c");
    if (!nob_cmd_run(&cmd)) return 1;

    return 0;
}
