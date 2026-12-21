// sub_3A15A @ 0x3a15a size 0x5a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned __int8 __userpurge sub_3A15A@<al>(unsigned __int8 result@<al>, int a2@<esi>, int a3)
{
  unsigned __int16 v3; // dx
  __int16 v4; // cx
  char *v5; // ecx

  if ( *(_BYTE *)(a2 + 13) != 1 )
  {
    v3 = 0;
    while ( 1 )
    {
      v4 = *(_WORD *)(a3 + 2 * v3 + 214);
      if ( v4 != -1 )
      {
        v5 = (char *)&unk_D3A80 + 148 * v4;
        if ( v5[2] != 0 )
          break;
      }
      if ( ++v3 >= 2u )
        return result;
    }
    if ( (unsigned __int8)v5[137] > result && *((_WORD *)v5 + 12) != *((_WORD *)v5 + 11) )
    {
      result = v5[137];
      *(_BYTE *)(a2 + 16) = 1;
    }
  }
  return result;
}

