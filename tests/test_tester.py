import os

from tester import run_cpp


def test_cpp_paths_with_spaces(tmp_path):
    source = tmp_path / "echo program.cpp"
    source.write_text(
        "#include <iostream>\n"
        "int main(int argc, char**) {\n"
        "    if (argc != 1) return 1;\n"
        "    std::cout << std::cin.rdbuf();\n"
        "}\n"
    )
    input_file = tmp_path / "sample input.txt"
    input_file.write_text("hello world\n")
    output_file = tmp_path / "sample output.txt"

    output = run_cpp(
        str(source), str(input_file), output_file,
        skip_compile=False, is_windows=os.name == "nt",
    )

    assert output == output_file.read_text() == "hello world\n"
