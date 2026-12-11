#ifndef TEX_DUMP_H

#define TEX_DUMP_H

#include "diff.h"

int         TexDumpNode                 (FILE* tex_file, Node* node);

int         TreeTexDump                 (Tree* tree, const char* tex_filename);

int         TexDumpStart                (const char* tex_filename);

int         TexDumpFinish               (const char* tex_filename);

int         TexDumpSection              (const char* tex_filename, const char* section_name, const char* comment,
                                         const char* function, Tree* tree, const char* after_words);

int         TexDumpPlot                 (const char* tex_filename, const char* title, const char* function, const char* color,
                                         Tree* tree, double x_min, double x_max, double step);

int         TexDumpDoublePlot           (const char* tex_filename, const char* title, const char* function, const char* color,
                                         Tree* tree_1, Tree* tree_2, double x_min, double x_max, double step);

#endif