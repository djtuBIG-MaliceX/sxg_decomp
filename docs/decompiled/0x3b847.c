// sub_3B847 @ 0x3b847 size 0x3f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3B847(int a1)
{
  int result; // eax

  result = a1;
  if ( *(_BYTE *)(a1 + 313) == 1 )
  {
    *(_DWORD *)(a1 + 284) = sub_3D315;
  }
  else
  {
    if ( *(_BYTE *)(a1 + 313) != 3 )
    {
      *(_DWORD *)(a1 + 284) = sub_34EBC;
      return result;
    }
    *(_DWORD *)(a1 + 284) = sub_3D413;
  }
  *(_WORD *)(a1 + 292) = 0;
  return result;
}

