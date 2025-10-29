// Desired usage: ./file_processor <input> <output> [-t <threads>] [-h]

// 1. Set up your arguments


#define BOOLEAN_ARGS \
BOOLEAN_ARG(help, "-h", "Show help")\
BOOLEAN_ARG(lines, "-l", "Show line count")\
BOOLEAN_ARG(words, "-w", "Show word count")\
BOOLEAN_ARG(chars, "-c", "Show word count")\
BOOLEAN_ARG(bytes, "-b", "Show size in bytes")

#define OPTIONAL_ARGS \
OPTIONAL_STRING_ARG(input_file, "", "", "--filepath", "Input file path")\

// 2. Include easyargs
#include <stdio.h>
#include <tgmath.h>

#include "includes/easyargs.h"
#include "includes/Stringbuilder/StringBuilder.h"

int nearest_power_of_10(int n) {
    return pow(10, floor(log10(n)));
}

int getCharCount(char tofind, FILE * fp) {
    int count = 0;
    for (int c = getc(fp); c != EOF; c = getc(fp)) {
        if (c == tofind) {
            count++;
        }
    }
    return count;
}

int getCharCountNoRepeating(char tofind, FILE * fp) {
    int count = 0;
    int lastchar = -1;
    for (int c = getc(fp); c != EOF; c = getc(fp)) {
        if (c == tofind && (lastchar != c)) {
            count++;
        }

        lastchar = c;
    }
    return count;
}

void formatBytes(StringBuilder * outBuilder, long size) {
    char sizeInBytes[nearest_power_of_10(size) * sizeof(char)];
    sprintf(sizeInBytes, "%ld", size);
    append(outBuilder, sizeInBytes);
    append(outBuilder, " ");
}

void formatLines(FILE * input, StringBuilder * outBuilder) {
    int lineCount = getCharCount('\n', input);
    char lines[nearest_power_of_10(lineCount+1) * sizeof(char)];
    sprintf(lines, "%d", lineCount+1);
    append(outBuilder, lines);
    append(outBuilder, " ");
    rewind(input);
}

void formatWords(FILE * input, StringBuilder * outBuilder) {
    int wordCount = getCharCountNoRepeating(' ', input);
    char words[nearest_power_of_10(wordCount+1) * sizeof(char)];
    sprintf(words, "%d", wordCount+1);
    append(outBuilder, words);
    append(outBuilder, " ");
    rewind(input);
}

void formatChars(long size, StringBuilder * outBuilder) {
    int charCount = size;
    char chars[nearest_power_of_10(charCount+1) * sizeof(char)];
    sprintf(chars, "%d", charCount);
    append(outBuilder, chars);
    append(outBuilder, " ");
}

int main(int argc, char* argv[]) {
    // 3. Start with default arguments
    args_t args = make_default_args();

    // 4. If parsing fails OR help argument is passed, print help
    if (!parse_args(argc, argv, &args) || args.help) {
        print_help(argv[0]);
        return 1;
    }

    FILE * input;
    if (!args.input_file) {
        input = fdopen(0, "r");
    }else {
        input = fopen(args.input_file, "r");
    }


    if (!input) {
        printf("Error opening input file %s\n", args.input_file);
        return -1;
    }
    fseek(input, 0, SEEK_END);
    long size = ftell(input);
    if (size < 0) {
        printf("Error reading input file %s\n", args.input_file);
        return -1;
    }
    rewind(input);
    StringBuilder * outBuilder = createStringBuilder();
    if (args.bytes) {
        formatBytes(outBuilder, size);
    }

    if (args.lines) {
        formatLines(input, outBuilder);
    }

    if (args.words) {
        formatWords(input, outBuilder);
    }

    if (args.chars) {
        formatChars(size, outBuilder);
    }

    if (outBuilder->stringFragments->size == 0) {
        formatChars(size, outBuilder);
        formatLines(input, outBuilder);
        formatWords(input, outBuilder);
    }


    printf("%s%s", toString(outBuilder), args.input_file);
    return 0;
}


