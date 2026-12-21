// sub_3AC55 @ 0x3ac55 size 0x5a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_3AC55@<eax>(int a1@<edi>)
{
  int i; // esi
  int result; // eax

  *(_BYTE *)(a1 + 202) = 0;
  for ( i = *(_DWORD *)(a1 + 224); i != 0; i = *(_DWORD *)(i + 40) )
  {
    if ( *(_BYTE *)(i + 8) != 0 )
    {
      if ( *(_BYTE *)(i + 135) == 3 )
      {
        if ( *(_BYTE *)(a1 + 201) == 1 )
        {
          *(_BYTE *)(i + 134) = 1;
        }
        else
        {
          sub_37B76(i);
          result = sub_3952A(i);
        }
      }
      *(_BYTE *)(i + 135) = 0;
    }
  }
  if ( *(_BYTE *)(a1 + 5) == 0 )
    *(_BYTE *)(a1 + 218) &= ~2u;
  return result;
}

