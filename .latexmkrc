$pdf_mode = 1;
# All output (aux files, PDF, synctex) goes to build/.
$out_dir = 'build';
# Plain `latexmk` builds the shared document and every <name>_answers.tex (not the template).
@default_files = ('answers.tex', grep { $_ ne 'name_answers.tex' } glob('*_answers.tex'));
