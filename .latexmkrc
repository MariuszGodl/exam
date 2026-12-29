$pdf_mode = 1;
# PDFs go to the root; all other output (aux, log, synctex, ...) goes to build/.
$out_dir = '.';
$aux_dir = 'build';
# Plain `latexmk` builds the shared document and every <name>_answers.tex (not the template).
@default_files = ('answers.tex', grep { $_ ne 'name_answers.tex' } glob('*_answers.tex'));
