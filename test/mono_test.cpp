#include "mono/jit/jit.h"
#include "mono/metadata/assembly.h"

#include <iostream>
#include <fstream>

void InitMono()
{
    mono_set_assemblies_path("C:\\Users\\90457\\Favorites\\Learning\\CG\\GAMES104\\rmEngine\\rmEngine\\include\\3rdparty\\Mono\\lib\\4.5");

    MonoDomain* rootDomain = mono_jit_init("MyScriptRuntime");
    if (rootDomain == nullptr)
    {
        std::cerr << "Failed to initialize Mono runtime." << std::endl;
        return;
    }

    // Store the root domain pointer
    auto s_RootDomain = rootDomain;

    // Create an App Domain
    auto s_AppDomain = mono_domain_create_appdomain("MyAppDomain", nullptr);
    mono_domain_set(s_AppDomain, true);

    std::cout << "Mono initialized successfully." << std::endl;
}

void ShutdownMono()
{
    // Clean up the Mono runtime
    mono_jit_cleanup(mono_domain_get());
    std::cout << "Mono runtime cleaned up." << std::endl;
}

// read bytes from dll file
char* ReadBytes(const std::string& filepath, uint32_t* outSize)
{
    std::ifstream stream(filepath, std::ios::binary | std::ios::ate);
    
    if (!stream)
    {
        // Failed to open the file
        return nullptr;
    }

    std::streampos end = stream.tellg();
    stream.seekg(0, std::ios::beg);
    uint32_t size = end - stream.tellg();
    
    if (size == 0)
    {
        // File is empty
        return nullptr;
    }

    char* buffer = new char[size];
    stream.read((char*)buffer, size);
    stream.close();

    *outSize = size;
    return buffer;
}

// Load a C# assembly from a file and return the MonoAssembly pointer
MonoAssembly* LoadCSharpAssembly(const std::string& assemblyPath)
{
    uint32_t fileSize = 0;
    char* fileData = ReadBytes(assemblyPath, &fileSize);

    // NOTE: We can't use this image for anything other than loading the assembly because this image doesn't have a reference to the assembly
    MonoImageOpenStatus status;
    MonoImage* image = mono_image_open_from_data_full(fileData, fileSize, 1, &status, 0);

    if (status != MONO_IMAGE_OK)
    {
        const char* errorMessage = mono_image_strerror(status);
        // Log some error message using the errorMessage data
        return nullptr;
    }

    MonoAssembly* assembly = mono_assembly_load_from_full(image, assemblyPath.c_str(), &status, 0);
    mono_image_close(image);
    
    // Don't forget to free the file data
    delete[] fileData;

    return assembly;
}

// Print all types in the assembly
void PrintAssemblyTypes(MonoAssembly* assembly)
{
    MonoImage* image = mono_assembly_get_image(assembly);
    const MonoTableInfo* typeDefinitionsTable = mono_image_get_table_info(image, MONO_TABLE_TYPEDEF);
    int32_t numTypes = mono_table_info_get_rows(typeDefinitionsTable);

    for (int32_t i = 0; i < numTypes; i++)
    {
        uint32_t cols[MONO_TYPEDEF_SIZE];
        mono_metadata_decode_row(typeDefinitionsTable, i, cols, MONO_TYPEDEF_SIZE);

        const char* nameSpace = mono_metadata_string_heap(image, cols[MONO_TYPEDEF_NAMESPACE]);
        const char* name = mono_metadata_string_heap(image, cols[MONO_TYPEDEF_NAME]);

        printf("%s.%s\n", nameSpace, name);
    }
}

void mono_test_main()
{
    InitMono();

    // Load the assembly
    MonoAssembly* assembly = LoadCSharpAssembly("C:\\Users\\90457\\Favorites\\Learning\\CG\\GAMES104\\rmEngine\\CSharpTesting\\CSharpTesting\\bin\\Debug\\CSharpTesting.dll");
    if (assembly == nullptr)
    {
        std::cerr << "Failed to load assembly." << std::endl;
        return;
    }

    // Print all types in the assembly
    PrintAssemblyTypes(assembly);

    // Clean up
    ShutdownMono();
}