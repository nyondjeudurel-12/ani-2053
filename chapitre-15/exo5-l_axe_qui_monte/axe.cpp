#include "NKRenderer/Mesh/NkDAELoader.h"
#include <cstdio>

int main()
{
    const char *files[] = {"zup.dae", "yup.dae"};

    for (const char *file : files)
    {
        nkentseu::renderer::NkGLTFMeshData mesh;

        if (!nkentseu::renderer::LoadDAE(nkentseu::NkString(file), mesh))
        {
            std::printf("%s : REFUSE\n", file);
            continue;
        }

        std::printf("%s : %u sommets\n",
                    file, static_cast<unsigned>(mesh.vertices.Size()));

        for (unsigned i = 0; i < mesh.vertices.Size(); ++i)
        {
            const auto &p = mesh.vertices[i].pos;
            std::printf("(%.1f, %.1f, %.1f)\n", p.x, p.y, p.z);
        }
    }

    return 0;
}