# Filesystem

- `backup.c` copies a directory tree: regular files become hard links, symbolic links are recreated, directories are created recursively.
- `file_processor.c` runs requests against a data file: `R <start> <end>` reads a range, `W <offset> <text>` inserts text, `Q` quits. Results go to `read_results.txt`. Uses file descriptors and `lseek`.

Files in `samples/` are sample data.

## Sample output (excerpt)

```
$ file_processor data.txt requests.txt
$ cat read_results.txt data.txt
Hello
Hello_Linux_
Hello_Linux_SystemsWorld
```
