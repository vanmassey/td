/* td.c -- tiny todo list
   Copyright (C) 2026 mvanm

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

#ifdef HAVE_CONFIG_H
# include <config.h>
#else
# include "config.h"
#endif

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef PACKAGE_NAME
# define PACKAGE_NAME "td"
#endif
#ifndef PACKAGE_VERSION
# define PACKAGE_VERSION "1.0"
#endif
#ifndef PACKAGE_BUGREPORT
# define PACKAGE_BUGREPORT "https://github.com/vanmassey/td/issues"
#endif
#ifndef PACKAGE_URL
# define PACKAGE_URL "https://github.com/vanmassey/td"
#endif

#ifdef _WIN32
# define HOME_ENV "USERPROFILE"
#else
# define HOME_ENV "HOME"
#endif

#define MAX_LINE 1024
#define MAX_ITEMS 4096

const char *program_name = PACKAGE_NAME;

typedef struct
{
  int done;
  char text[MAX_LINE];
} Item;

static void
set_program_name (const char *argv0)
{
  const char *p;
  const char *base;

  if (!argv0 || !argv0[0])
    return;

  base = argv0;
  for (p = argv0; *p; p++)
    if (*p == '/' || *p == '\\')
      base = p + 1;
  program_name = base;
}

static void
usage (int status)
{
  if (status != EXIT_SUCCESS)
    fprintf (stderr, "Try '%s --help' for more information.\n",
             program_name);
  else
    {
      printf ("Usage: %s [OPTION]... [COMMAND] [ARG]...\n", program_name);
      printf ("Manage a small todo list stored in the user's home directory.\n");
      printf ("\n");
      printf ("Commands:\n");
      printf ("  (none)              list open items\n");
      printf ("  ls, list            list all items\n");
      printf ("  add TEXT            add a new item\n");
      printf ("  done N              mark item N done\n");
      printf ("  undo N              mark item N open\n");
      printf ("  rm N                delete item N\n");
      printf ("  clear               delete completed items\n");
      printf ("\n");
      printf ("Options:\n");
      printf ("  -h, --help          display this help and exit\n");
      printf ("  -V, --version       output version information and exit\n");
      printf ("\n");
      printf ("The list is stored in $%s/.td_todos.\n", HOME_ENV);
      printf ("\n");
      printf ("Report bugs to: %s\n", PACKAGE_BUGREPORT);
      printf ("%s home page: <%s>\n", PACKAGE_NAME, PACKAGE_URL);
    }

  exit (status);
}

static void
version (void)
{
  printf ("%s %s\n", PACKAGE_NAME, PACKAGE_VERSION);
  printf ("Copyright (C) 2026 mvanm\n");
  printf ("License GPLv3+: GNU GPL version 3 or later"
          " <https://gnu.org/licenses/gpl.html>.\n");
  printf ("This is free software: you are free to change and redistribute it.\n");
  printf ("There is NO WARRANTY, to the extent permitted by law.\n");
  exit (EXIT_SUCCESS);
}

static int
db_path (char *buf, size_t n)
{
  const char *home = getenv (HOME_ENV);

  if (!home || !home[0])
    return -1;
  if (snprintf (buf, n, "%s/.td_todos", home) >= (int) n)
    return -1;
  return 0;
}

static int
load_items (Item *items, int *count)
{
  char path[512];
  FILE *fp;
  char line[MAX_LINE];

  if (db_path (path, sizeof path) != 0)
    return -1;

  *count = 0;
  fp = fopen (path, "r");
  if (!fp)
    return errno == ENOENT ? 0 : -1;

  while (fgets (line, sizeof line, fp) && *count < MAX_ITEMS)
    {
      size_t len = strlen (line);
      Item *it;
      const char *bar;

      while (len && (line[len - 1] == '\n' || line[len - 1] == '\r'))
        line[--len] = '\0';
      if (!line[0])
        continue;

      bar = strchr (line, '|');
      if (!bar)
        continue;

      it = &items[*count];
      it->done = (line[0] == '1');
      snprintf (it->text, sizeof it->text, "%s", bar + 1);
      (*count)++;
    }

  if (ferror (fp))
    {
      fclose (fp);
      return -1;
    }
  if (fclose (fp) != 0)
    return -1;
  return 0;
}

static int
save_items (Item *items, int count)
{
  char path[512];
  FILE *fp;
  int i;

  if (db_path (path, sizeof path) != 0)
    return -1;

  fp = fopen (path, "w");
  if (!fp)
    {
      fprintf (stderr, "%s: cannot write %s\n", program_name, path);
      return -1;
    }

  for (i = 0; i < count; i++)
    fprintf (fp, "%d|%s\n", items[i].done ? 1 : 0, items[i].text);

  if (fclose (fp) != 0)
    {
      fprintf (stderr, "%s: error closing %s\\n", program_name, path);
      return -1;
    }
  return 0;
}

static void
print_list (Item *items, int count, int all)
{
  int i;
  int shown = 0;

  for (i = 0; i < count; i++)
    {
      if (!all && items[i].done)
        continue;
      printf ("%3d  %s  %s\n", i + 1,
              items[i].done ? "[x]" : "[ ]", items[i].text);
      shown++;
    }

  if (!shown)
    puts (all ? "(empty)" : "(no open items)");
}

static int
parse_index (const char *s, int count)
{
  char *end;
  long n;

  if (!s || !s[0])
    return -1;

  errno = 0;
  n = strtol (s, &end, 10);
  if (errno == ERANGE || *end != 0 || n < 1 || n > count)
    return -1;

  return (int) n - 1;
}
static void
join_args (char *out, size_t n, int argc, char **argv, int start)
{
  int i;

  out[0] = '\0';
  for (i = start; i < argc; i++)
    {
      if (out[0])
        strncat (out, " ", n - strlen (out) - 1);
      strncat (out, argv[i], n - strlen (out) - 1);
    }
}

int
main (int argc, char **argv)
{
  Item *items;
  int count = 0;
  const char *cmd;
  int argi = 1;

  set_program_name (argv[0]);

  items = calloc (MAX_ITEMS, sizeof *items);
  if (!items)
    {
      fprintf (stderr, "%s: memory exhausted\n", program_name);
      return EXIT_FAILURE;
    }

  while (argi < argc && argv[argi][0] == '-')
    {
      if (!strcmp (argv[argi], "--"))
        {
          argi++;
          break;
        }
      if (!strcmp (argv[argi], "-h") || !strcmp (argv[argi], "--help"))
        usage (EXIT_SUCCESS);
      if (!strcmp (argv[argi], "-V") || !strcmp (argv[argi], "--version"))
        version ();
      fprintf (stderr, "%s: unrecognized option '%s'\n",
               program_name, argv[argi]);
      usage (EXIT_FAILURE);
    }

  if (load_items (items, &count) != 0)
    {
      fprintf (stderr, "%s: cannot locate home directory\n", program_name);
      return EXIT_FAILURE;
    }

  if (argi >= argc)
    {
      print_list (items, count, 0);
      return EXIT_SUCCESS;
    }

  cmd = argv[argi];

  if (!strcmp (cmd, "ls") || !strcmp (cmd, "list"))
    {
      print_list (items, count, 1);
      return EXIT_SUCCESS;
    }

  if (!strcmp (cmd, "add"))
    {
      char text[MAX_LINE];

      if (argi + 1 >= argc)
        usage (EXIT_FAILURE);
      if (count >= MAX_ITEMS)
        {
          fprintf (stderr, "%s: list full\n", program_name);
          return EXIT_FAILURE;
        }
      join_args (text, sizeof text, argc, argv, argi + 1);
      items[count].done = 0;
      snprintf (items[count].text, sizeof items[count].text, "%s", text);
      count++;
      if (save_items (items, count) != 0)
        return EXIT_FAILURE;
      printf ("added %d: %s\n", count, text);
      return EXIT_SUCCESS;
    }

  if (!strcmp (cmd, "done") || !strcmp (cmd, "undo") || !strcmp (cmd, "rm"))
    {
      int idx = parse_index (argi + 1 < argc ? argv[argi + 1] : NULL, count);

      if (idx < 0)
        {
          fprintf (stderr, "%s: need a valid item number\n", program_name);
          return EXIT_FAILURE;
        }
      if (!strcmp (cmd, "rm"))
        {
          memmove (&items[idx], &items[idx + 1],
                   (size_t) (count - idx - 1) * sizeof (Item));
          count--;
        }
      else
        items[idx].done = strcmp (cmd, "done") == 0;
      if (save_items (items, count) != 0)
        return EXIT_FAILURE;
      return EXIT_SUCCESS;
    }

  if (!strcmp (cmd, "clear"))
    {
      int i;
      int w = 0;

      for (i = 0; i < count; i++)
        if (!items[i].done)
          items[w++] = items[i];
      count = w;
      if (save_items (items, count) != 0)
        return EXIT_FAILURE;
      return EXIT_SUCCESS;
    }

  fprintf (stderr, "%s: unrecognized command '%s'\n", program_name, cmd);
  usage (EXIT_FAILURE);
  return EXIT_FAILURE;
}
