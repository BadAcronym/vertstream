#ifndef VERTSTREAM_H
#define VERTSTREAM_H

#include "pd_int_types.h"
#include "pd_string_view.h"

#define s_global     static
#define f_internal   static
#define v_persistent static

#define VS_OBJ_LINE_BUFSIZE 64

typedef struct VSVertex
{
    f32 x;
    f32 y;
    f32 z;
    f32 w;
}
VSVertex;

typedef struct VSTriple
{
    f32 x;
    f32 y;
    f32 z;
}
VSTriple;

typedef struct VSFace
{
    u32 *vx;
    u32 *tx;
    u32 *nm;
}
VSFace;

typedef struct VSMesh
{
    VSVertex *vertices;
    VSFace   *faces;
    // PERF: probably don't want to give a vector of faces with has a vector of indices.
    // don't we? if we give back a vector of indices, we assume that we're always gonna
    // have tris? idk what the conventions are, but I do want to be able to handle more
    // than tris, except if vulkan and the other APIs expect tris only.
    VSTriple *spaces;
    VSTriple *texCoords;
    VSTriple *normals;
}
VSMesh;

typedef struct VSModel
{
    StringView name;
    VSMesh     *meshes;
}
VSModel;

extern VSModel vsReadModel
(
    const char *filepath
);

extern VSModel vsReadObj
(
    StringView data
);

extern void vsFreeModel
(
    VSModel *model
);

#endif
