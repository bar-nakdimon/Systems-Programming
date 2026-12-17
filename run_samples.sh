#!/bin/sh
# Runs every program on its sample input inside build/work.
# Set RUNNER to prefix each program, e.g. with Valgrind.
set -e
ROOT=$(pwd)
BIN=$ROOT/build
W=$BIN/work
rm -rf "$W"
mkdir -p "$W"
run() { echo; echo "== $1"; }

run "01 tournament"
mkdir "$W/p" && cp 01-processes/samples/G?.txt "$BIN/gladiator" "$W/p/"
(cd "$W/p" && $RUNNER "$BIN/tournament" && cat G1_log.txt)

run "01 file_sync"
cp -r 01-processes/samples/sync_src 01-processes/samples/sync_dst "$W/p/"
touch -d '2020-01-01' "$W/p/sync_dst/notes.txt"
(cd "$W/p" && $RUNNER "$BIN/file_sync" sync_src sync_dst)

run "02 backup"
mkdir "$W/f" && cp -r 02-filesystem/samples/. "$W/f/"
ln -s a.txt "$W/f/tree/link_to_a"
(cd "$W/f" && $RUNNER "$BIN/backup" tree copy && ls -liR tree copy | awk 'NF > 3 {print $1, $2, $3, $NF} NF < 3')

run "02 file_processor"
(cd "$W/f" && $RUNNER "$BIN/file_processor" data.txt requests.txt && cat read_results.txt data.txt)

run "03 focus mode (2 rounds, 3 inputs each)"
$RUNNER "$BIN/ex3" Focus-Mode 2 3 < 03-signals/samples/focus_input.txt

# stdbuf keeps output line buffered, so forked children do not repeat it when piped.
run "04 cpu scheduler (time quantum 2)"
stdbuf -oL $RUNNER "$BIN/ex3" CPU-Scheduler 04-cpu-scheduler/samples/processes.csv 2

run "05 guessing game"
# The game does not set its exit status; only fail on Valgrind errors (99).
$RUNNER "$BIN/guess_game" < 05-assembly-x86-64/samples/game_input.txt || [ $? -ne 99 ]
echo

for n in 31 33 34 37; do
    run "05 pstring option $n"
    $RUNNER "$BIN/run_pstring" < 05-assembly-x86-64/samples/pstring_$n.txt
done

run "06 company manager"
$RUNNER "$BIN/company" < 06-c-memory/samples/session.txt
echo

run "07 cache simulator"
$RUNNER "$BIN/cache_sim"
$RUNNER "$BIN/test_cache"
