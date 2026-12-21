// sub_10EC4 @ 0x10ec4 size 0x22
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char *__thiscall sub_10EC4(char *P, char a2)
{
  sub_11D2A(P + 152);
  if ( (a2 & 1) != 0 )
    ExFreePool(P);
  return P;
}

