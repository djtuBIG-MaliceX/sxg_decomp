// ??_GULI@@QAEPAXI@Z_0 @ 0x11570 size 0x1c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__thiscall ULI::`scalar deleting destructor'(_DWORD *P, char a2)
{
  sub_11546(P);
  if ( (a2 & 1) != 0 )
    ExFreePool(P);
  return P;
}

