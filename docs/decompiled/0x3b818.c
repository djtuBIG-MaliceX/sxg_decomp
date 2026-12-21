// sub_3B818 @ 0x3b818 size 0x2f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3B818(int a1)
{
  int result; // eax

  result = a1;
  if ( *(_BYTE *)(a1 + 313) == 1 )
  {
    *(_WORD *)(a1 + 292) = 0;
    *(_DWORD *)(a1 + 284) = sub_3D102;
  }
  else
  {
    *(_DWORD *)(a1 + 284) = sub_34EBC;
  }
  return result;
}

