// ??_GULI@@QAEPAXI@Z_3 @ 0x12634 size 0x1c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char **__thiscall ULI::`scalar deleting destructor'(char **P, char a2)
{
  sub_11014(P);
  if ( (a2 & 1) != 0 )
    ExFreePool(P);
  return P;
}

