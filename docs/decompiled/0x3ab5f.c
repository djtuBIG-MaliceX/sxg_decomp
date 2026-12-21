// sub_3AB5F @ 0x3ab5f size 0x91
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_3AB5F@<eax>(int a1@<edi>)
{
  int i; // esi
  int result; // eax
  int j; // esi
  bool v4; // zf

  for ( i = *(_DWORD *)(a1 + 224); i != 0; i = *(_DWORD *)(i + 40) )
  {
    if ( *(_BYTE *)(i + 132) == 0x80
      && *(_BYTE *)(i + 8) == 0
      && *(_BYTE *)(i + 7) != 0
      && (*(_BYTE *)(i + 124) & 1) == 0 )
    {
      result = sub_3D08D(i);
    }
  }
  for ( j = *(_DWORD *)(a1 + 224); j != 0; j = *(_DWORD *)(j + 40) )
  {
    if ( *(_BYTE *)(j + 8) != 0 && *(_BYTE *)(j + 134) == 1 )
    {
      if ( *(_BYTE *)(j + 135) == 0 )
      {
        sub_37B76(j);
        result = sub_3952A(j);
      }
      *(_BYTE *)(j + 134) = 0;
    }
  }
  v4 = *(_BYTE *)(a1 + 5) == 1;
  *(_BYTE *)(a1 + 201) = 0;
  if ( v4 )
  {
    *(_BYTE *)(a1 + 213) = 0;
    *(_BYTE *)(a1 + 218) = 0;
  }
  else
  {
    *(_BYTE *)(a1 + 218) &= ~1u;
  }
  return result;
}

