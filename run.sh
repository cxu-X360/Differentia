pause()
{
	read -n 1 -s -r -p "${1:-Press any key to continue}"
	echo
}

clear_dir()
{
    DIR="$1"
    echo $DIR
    for file in "$DIR"*; do
		if [ -f "$file" ]; then
            rm $file
		fi
	done
}

clear_log()
{
	clear_dir logs/text_logs/
	clear_dir logs/dot-files/
	clear_dir logs/pictures/
	find ./ -name "*ctoks*" -type f -exec rm -f {} \;
	echo "logs deleted"
}

clear
clear_log
tree_dir="includes/Tree"
gcc -Wall -Wno-unused-variable -Wno-unused-value -Wextra -Wshadow -Wconversion -lm "$1" $tree_dir/Tree_implement.c $tree_dir/debug_impliment.c $tree_dir/graph_manager.c $tree_dir/Tree_printer.c  src/calculation.c src/DSL.c src/operations.c src/syntax_parser.c src/debuging.c src/differentiation.c src/make_latex.c -o main.out
pause
time ./main.out

echo
echo "Create png starts"
	DIR="logs/dot-files/"
	PNG_FILE_NAME="logs/pictures/graph_pict"
	num_files=0

	for file in $(ls "$DIR" -tr); do	
		if [ -f "$DIR$file" ]; then
			((num_files++))
			echo "Dot file: $DIR$file"
			dot -Tpng "$DIR$file" -o "$PNG_FILE_NAME"_"$file".png
			echo PNG file: "$PNG_FILE_NAME"_"$file".png
			echo
		fi
	done
echo "Create png ends"

latexmk -pdf logs/text_logs/ctoks.tex
./ctoks.pdf

