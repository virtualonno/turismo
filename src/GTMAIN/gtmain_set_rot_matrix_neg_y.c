void set_rot_matrix_neg_y(unsigned int *m) __asm__("gtmain_set_rot_matrix_neg_y");
#include "common_set_rot_matrix_neg_y.inl"
asm("\t.globl\tset_rot_matrix_neg_y\nset_rot_matrix_neg_y = gtmain_set_rot_matrix_neg_y\n");

