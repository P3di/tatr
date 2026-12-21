#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define TATR_NAME 	 "tatr"
#define TATR_DESCRIPTION "Task Tracker"
#define TATR_VERSION	 "0.1.0"

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))
#define UNUSED(data)	(void)data

typedef struct Command Command;
struct Command {
	const char *name;
	const char *description;
	const char *usage;
	const char *alias;
	int (*run)(Command *self, const char *program, int argc, char **argv);
};

int cmd_init(Command *self, const char *program, int argc, char **argv);
int cmd_list(Command *self, const char *program, int argc, char **argv);
int cmd_new(Command *self, const char *program, int argc, char **argv);
int cmd_summary(Command *self, const char *program, int argc, char **argv);
int cmd_help(Command *self, const char *program, int argc, char **argv);
int cmd_version(Command *self, const char *program, int argc, char **argv);

Command commands[6] = {
	{
		.name 		 = "init",
		.description 	 = "Initialize new tasks/ directory if not exists",
		.usage 		 = "[OPTIONS]",
		.alias 		 = NULL,
		.run 	 	 = cmd_init
	},
	{
		.name 		 = "list",
		.description 	 = "List and filter tasks",
		.usage 		 = "[OPTIONS]",
		.alias 		 = "ls",
		.run 	 	 = cmd_list
	},
	{
		.name 		 = "new",
		.description 	 = "Create a new task",
		.usage 		 = "<NAME> [OPTIONS]",
		.alias 		 = NULL,
		.run 	 	 = cmd_new
	},
	{
		.name 		 = "summary",
		.description 	 = "Print the summary of tasks",
		.usage 		 = "[OPTIONS]",
		.alias 		 = NULL,
		.run 	 	 = cmd_summary
	},
	{
		.name 		 = "help",
		.description 	 = "Show usage",
		.usage 		 = "[OPTIONS]",
		.alias 		 = NULL,
		.run 	 	 = cmd_help
	},
	{
		.name 		 = "version",
		.description 	 = "Show "TATR_NAME" version",
		.usage 		 = "[OPTIONS]",
		.alias 		 = NULL,
		.run 	 	 = cmd_version
	},
};

void print_available_commands(const char *program)
{
	printf("%s - %s\n", program, TATR_DESCRIPTION);
	printf("Usage: %s <command> [args]\n\n", program);

	int longest_cmd = 0;
	for (size_t i = 0; i < ARRAY_SIZE(commands); ++i) {
		if (longest_cmd < (int)strlen(commands[i].name)) {
			longest_cmd = strlen(commands[i].name);
		}
	}

	printf("Commands:\n");
	for (size_t i = 0; i < ARRAY_SIZE(commands); ++i) {
		printf("  %-*s    %s\n", longest_cmd, commands[i].name, commands[i].description);
	}
	printf("\nUse `%s <command> --help` to learn more about a command.\n", program);
}

int cmd_init(Command *self, const char *program, int argc, char **argv)
{
	UNUSED(program);
	UNUSED(argc);
	UNUSED(argv);

	fprintf(stderr, "INFO: CMD %s executed.\n", self->name);
	return 0;
}

int cmd_list(Command *self, const char *program, int argc, char **argv)
{
	UNUSED(program);
	UNUSED(argc);
	UNUSED(argv);

	fprintf(stderr, "INFO: CMD %s executed.\n", self->name);
	return 0;
}

int cmd_new(Command *self, const char *program, int argc, char **argv)
{
	UNUSED(program);
	UNUSED(argc);
	UNUSED(argv);

	fprintf(stderr, "INFO: CMD %s executed.\n", self->name);
	return 0;
}

int cmd_summary(Command *self, const char *program, int argc, char **argv)
{
	UNUSED(program);
	UNUSED(argc);
	UNUSED(argv);

	fprintf(stderr, "INFO: CMD %s executed.\n", self->name);
	return 0;
}

int cmd_help(Command *self, const char *program, int argc, char **argv)
{
	UNUSED(argc);
	UNUSED(argv);

	fprintf(stderr, "INFO: CMD %s executed.\n", self->name);
	print_available_commands(program);
	return 0;
}

int cmd_version(Command *self, const char *program, int argc, char **argv)
{
	UNUSED(program);
	UNUSED(argc);
	UNUSED(argv);

	fprintf(stderr, "INFO: CMD %s executed.\n", self->name);
	printf("%s version %s\n", program, TATR_VERSION);
	return 0;
}

int main(int argc, char **argv) {
	if (argc < 2) {
		print_available_commands(argv[0]);
		return 0;
	}

	for (size_t i = 0; i < ARRAY_SIZE(commands); ++i) {
		if (strcmp(argv[1], commands[i].name) == 0 || (commands[i].alias != NULL && strcmp(argv[1], commands[i].alias) == 0)) {
			return commands[i].run(&commands[i], argv[0], argc-1, argv+1);
		}
	}

	fprintf(stderr, "%s: unknown command `%s`\n", argv[0], argv[1]);
	print_available_commands(argv[0]);
	return 1;
}
