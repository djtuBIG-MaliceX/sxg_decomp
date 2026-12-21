// sub_1E027 @ 0x1e027 size 0x55
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_1E027@<eax>(__int16 a1@<ax>)
{
  int v1; // eax
  __int16 v2; // cx

  v1 = 2 * a1;
  v2 = *(_WORD *)((char *)&unk_4BB18 - v1);
  LOWORD(v1) = *(__int16 *)((char *)word_4BA18 + v1);
  word_CBA68 = v2;
  word_CBA82 = v2;
  word_CBA6C = v1;
  word_CBA86 = v1;
  sub_1F243(1, &unk_486AC);
  sub_1F243(1, &unk_486AE);
  return sub_1F243(2, &unk_486B1);
}

