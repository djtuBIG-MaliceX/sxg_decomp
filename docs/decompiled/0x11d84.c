// ??_GULI@@QAEPAXI@Z_1 @ 0x11d84 size 0x1c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int *__thiscall ULI::`scalar deleting destructor'(int *P, char a2)
{
  sub_11D6C(P);
  if ( (a2 & 1) != 0 )
    ExFreePool(P);
  return P;
}

