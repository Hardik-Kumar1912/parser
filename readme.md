Minimal ELF Parser

A lightweight C++ tool to parse and display the internal structure of ELF (Executable and Linkable Format) files. This project was built to understand how object files are structured and how linkers/loaders interpret binary sections.


How to use
1. Clone the files
Create elf_parser.cpp and paste the code.

2. Create a test object file
You need an ELF file to parse. You can create a dummy one from a simple C file:
Bash
echo "int main() { return 0; }" > dummy.c
gcc -c dummy.c -o dummy.o

3. Compile the parser
Bash
g++ elf_parser.cpp -o parser

4. Run it
Bash
./parser dummy.o

Future Improvements
Add support for parsing the Symbol Table (.symtab) to list function names.
Add support for Program Headers (segments used by the loader).