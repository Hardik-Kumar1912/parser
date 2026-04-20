#include <iostream>
#include <fstream>
#include <vector>
#include <elf.h> 
#include <cstring>

using namespace std;

int main(int argc, char** argv) {

    if(argc < 2){
        cerr<<"Usage: "<< argv[0]<<" <elf_file>"<<endl;
        return 1;
    }

    const char* filename = argv[1];
    
    //Open
    ifstream file(filename, ios::binary);
    if (!file) {
        cerr << "Error: Could not open file " << filename << endl;
        return 1;
    }

    //Read
    Elf64_Ehdr elf_header;
    file.read(reinterpret_cast<char*>(&elf_header), sizeof(Elf64_Ehdr));

    if (memcmp(elf_header.e_ident, ELFMAG, SELFMAG) != 0) {
        cerr << "Error: Not a valid ELF file." << endl;
        return 1;
    }

    cout << "=== ELF Header Info ===" << endl;
    cout << "Magic: ELF verified!" << endl;
    cout << "Entry point address: 0x" << hex << elf_header.e_entry << dec << endl;
    cout << "Section header offset: " << elf_header.e_shoff << " bytes" << endl;
    cout << "Number of section headers: " << elf_header.e_shnum << endl;
    cout << "-----------------------" << endl;

    file.seekg(elf_header.e_shoff, ios::beg);
    vector<Elf64_Shdr> section_headers(elf_header.e_shnum);
    file.read(reinterpret_cast<char*>(section_headers.data()), elf_header.e_shnum * sizeof(Elf64_Shdr));

    //String Table
    Elf64_Shdr& shstrtab_header = section_headers[elf_header.e_shstrndx];
    vector<char> shstrtab(shstrtab_header.sh_size);
    
    file.seekg(shstrtab_header.sh_offset, ios::beg);
    file.read(shstrtab.data(), shstrtab_header.sh_size);

    cout << "\n=== Section Headers ===" << endl;
    for (int i = 0; i < elf_header.e_shnum; i++) {

        const char* name = shstrtab.data() + section_headers[i].sh_name;
        
        if (strlen(name) > 0) {
            cout << "[" << i << "] " << name << "\t (Size: " << section_headers[i].sh_size << " bytes)" << endl;
        }
    }

    file.close();
    return 0;
}