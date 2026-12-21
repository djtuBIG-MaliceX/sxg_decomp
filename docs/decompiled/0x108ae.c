// ??_GULI@@QAEPAXI@Z @ 0x108ae size 0x1c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__thiscall ULI::`scalar deleting destructor'(_DWORD *P, char a2)
{
  sub_1055C(P);
  if ( (a2 & 1) != 0 )
    ExFreePool(P);
  return P;
}

