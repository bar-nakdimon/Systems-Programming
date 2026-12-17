# Filesystem

Working with files and directories through system calls.

## Programs

| File | What it does |
|---|---|
| `backup.c` | Copies a directory tree using hard links and recreates symbolic links |
| `file_processor.c` | Runs read and insert requests on a data file with `lseek`, `read` and `write` |

## Run

```sh
make
build/backup <source> <backup>                 # <backup> must not exist
build/file_processor <data> <requests>         # edits <data> in place
```

Requests: `R <start> <end>` reads a range, `W <offset> <text>` inserts text, `Q` quits. Read results are written to `read_results.txt`.

## Example

Sample data `HelloSystemsWorld` with the requests in `samples/requests.txt`:

```text
read_results.txt:
Hello
Hello_Linux_

data.txt:
Hello_Linux_SystemsWorld
```
