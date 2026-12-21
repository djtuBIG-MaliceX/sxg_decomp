// sub_31832 @ 0x31832 size 0x12
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_31832()
{
  int result; // eax

  result = dword_EB780;
  *(_DWORD *)dword_EB780 = 0;
  word_EB784 = 1;
  return result;
}

