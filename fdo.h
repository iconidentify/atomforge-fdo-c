/*
 * fdo.h - C89 core for FDO (Field Data Object) binary compiler/decompiler.
 *
 * 1:1 byte parity with the Java reference (BinaryEncoder/BinaryDecoder).
 * Focus: the core encode/decode of atom frames. No text DSL/parser.
 *
 * This is the part that C programs on A/UX can use to produce/consume
 * FDO bytes when talking to systems like dialtone.
 *
 * Style: portable C89, compiles with gcc 2.7.2.3 on A/UX and modern hosts.
 * Prototypes are ANSI in the header; K&R definitions are used in the .c
 * for maximum compatibility with the ancient compiler, following the
 * conventions of vintage A/UX toolchains.
 *
 * Encoding: supports all styles (FULL preferred for compiler output parity).
 * Decoding: supports all 8 styles + large atom reassembly (UNI 4/5/6).
 */

#ifndef FDO_H
#define FDO_H

/*
 * FdoFrame: a single atom in the stream.
 * proto: 0-127 (protocol id)
 * atom: 0-255 (atom number within protocol)
 * data: pointer to payload bytes (owned by caller for encode; decoder
 *       allocates per-frame data that must be freed via fdo_free_frames)
 * len: number of bytes in data
 */
typedef struct FdoFrame {
    unsigned char proto;
    unsigned char atom;
    unsigned char *data;
    unsigned long len;
} FdoFrame;

/*
 * fdo_encode: compile a list of frames to binary bytes (the "compiler").
 *
 * If full_only != 0, always emit FULL/PREFIX styles (matches FdoCompiler
 * default for fidelity with Ada32.dll outputs). If 0, uses the compact
 * style selection heuristic.
 *
 * Returns 0 on success, -1 on error (e.g. buffer too small).
 * On success, *written contains the number of bytes emitted.
 */
int fdo_encode(const FdoFrame *frames, int nframes,
               unsigned char *out, unsigned long out_cap,
               unsigned long *written,
               int full_only);

/*
 * fdo_decode: decompile binary bytes into frames (the "decompiler").
 *
 * Allocates a FdoFrame array and per-frame data buffers.
 * Caller must pass the results to fdo_free_frames when done.
 *
 * Returns 0 on success, -1 on malformed data or OOM.
 * On success, *frames_out points to the allocated array, *n_out is count.
 */
int fdo_decode(const unsigned char *in, unsigned long in_len,
               FdoFrame **frames_out, int *n_out);

/*
 * Free the array and all data buffers allocated by fdo_decode.
 */
void fdo_free_frames(FdoFrame *frames, int n);

/*
 * Convenience: encode using full_only=1 (typical for compiler use).
 */
int fdo_compile_frames(const FdoFrame *frames, int nframes,
                       unsigned char *out, unsigned long out_cap,
                       unsigned long *written);

/*
 * Simple self-test hook (optional). Returns 0 if internal checks pass.
 */
int fdo_selftest(void);

#endif /* FDO_H */
