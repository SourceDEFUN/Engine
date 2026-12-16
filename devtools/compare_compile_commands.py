# (AI:W) - AI wrote this code, this file is temporary. Read more about (AI:*) @ https://0rwx.com/
# do i sound professional yet?

import json
import os
import shlex
import sys
from collections import defaultdict

def load_and_normalize(filepath):
    with open(filepath, 'r', encoding='utf-8') as f:
        data = json.load(f)

    normalized = defaultdict(list)
    
    for entry in data:
        directory = entry.get('directory', '')
        # Normalize the source file path relative to its working directory
        raw_file = entry.get('file', '')
        abs_file = os.path.normpath(os.path.join(directory, raw_file))

        # Unify 'command' string and 'arguments' list
        if 'arguments' in entry:
            args = entry['arguments']
        elif 'command' in entry:
            args = shlex.split(entry['command'])
        else:
            args = []

        # Filter out the compiler binary (args[0]) and output flags (-o <file>)
        clean_flags = set()
        skip_next = False
        for i, arg in enumerate(args[1:], start=1):
            if skip_next:
                skip_next = False
                continue
            if arg == '-o':
                skip_next = True
                continue
            if arg.startswith('-o'):
                continue
            # Ignore the source file itself in the arguments list
            if os.path.normpath(os.path.join(directory, arg)) == abs_file:
                continue
                
            clean_flags.add(arg)

        normalized[abs_file].append(clean_flags)

    return normalized

def main():
    if len(sys.argv) != 3:
        print("Usage: python3 compare_compile_commands.py <file1.json> <file2.json>")
        sys.exit(1)

    db1 = load_and_normalize(sys.argv[1])
    db2 = load_and_normalize(sys.argv[2])

    files1 = set(db1.keys())
    files2 = set(db2.keys())

    only_in_1 = files1 - files2
    only_in_2 = files2 - files1
    common_files = files1 & files2

    print(f"Files only in {sys.argv[1]}: {len(only_in_1)}")
    print(f"Files only in {sys.argv[2]}: {len(only_in_2)}")
    print(f"Common files: {len(common_files)}\n")

    diffs = 0
    for f in sorted(common_files):
        # Compare sets of flags (assumes 1 compile command per file; adapt if multi-target)
        flags1 = db1[f][0]
        flags2 = db2[f][0]

        if flags1 != flags2:
            diffs += 1
            if diffs <= 20:  # Cap console spam
                print(f"--- Diff in {f} ---")
                for removed in sorted(flags1 - flags2):
                    print(f"  - {removed}")
                for added in sorted(flags2 - flags1):
                    print(f"  + {added}")

    print(f"\nTotal common files with flag differences: {diffs}")

if __name__ == '__main__':
    main()
