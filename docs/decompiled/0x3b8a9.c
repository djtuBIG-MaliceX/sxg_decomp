// sub_3B8A9 @ 0x3b8a9 size 0x31
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3B8A9(int a1)
{
  int result; // eax

  if ( *(_BYTE *)(a1 + 313) == 1 )
    goto LABEL_4;
  if ( *(_BYTE *)(a1 + 313) == 2 )
  {
    result = sub_3D63D(a1);
    goto LABEL_5;
  }
  result = *(unsigned __int8 *)(a1 + 313) - 3;
  if ( *(_BYTE *)(a1 + 313) == 3 )
LABEL_4:
    result = sub_3D5E6(a1);
LABEL_5:
  *(_DWORD *)(a1 + 284) = sub_34EBC;
  return result;
}

