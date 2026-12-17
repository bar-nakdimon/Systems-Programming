# Company Manager

An interactive program that manages workers, projects and project features: join or leave the company, open and join projects, add and remove features.

## What it exercises

- Dynamic arrays with `calloc`, `realloc` and `free`
- Linked lists (project features)
- Keeping two-way references between workers and projects consistent

## Run

```sh
make
build/company_manager                                        # interactive
build/company_manager < c/company-manager/samples/session.txt
```

## Example

```text
Project: Kernel
Workers in this project:
- Alice
- Bob
Features of the project:
paging
```
