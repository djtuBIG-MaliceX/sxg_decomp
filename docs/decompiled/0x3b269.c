// sub_3B269 @ 0x3b269 size 0x9d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __usercall sub_3B269@<al>(int a1@<eax>)
{
  unsigned __int8 v1; // cl
  unsigned __int8 *v2; // esi
  unsigned __int8 v3; // dl
  unsigned __int8 v4; // bl
  unsigned __int16 v5; // cx
  unsigned __int8 v6; // dl

  if ( *(_BYTE *)(a1 + 298) == 1 )
  {
    v1 = *(_BYTE *)(a1 + 316);
    v2 = (unsigned __int8 *)(a1 + 256);
    v3 = *(_BYTE *)(a1 + 256);
    if ( v3 >= v1 )
    {
      LOBYTE(a1) = *(_BYTE *)(a1 + 318);
      if ( (unsigned __int8)a1 < v3 )
        *v2 = a1;
    }
    else
    {
      *v2 = v1;
    }
  }
  else if ( (*(_BYTE *)(*(_DWORD *)(a1 + 276) + 9) & 0xF0) == 0 )
  {
    v4 = *(_BYTE *)(a1 + 316);
    v5 = *(unsigned __int8 *)(a1 + 257) + (*(unsigned __int8 *)(a1 + 256) << 7);
    v6 = *(_BYTE *)(a1 + 317);
    if ( (unsigned __int16)(v4 + (v6 << 7)) >= v5
      || (v6 = *(_BYTE *)(a1 + 319), (unsigned __int16)((v4 = *(_BYTE *)(a1 + 318)) + (v6 << 7)) < v5) )
    {
      *(_BYTE *)(a1 + 256) = v6;
      *(_BYTE *)(a1 + 257) = v4;
    }
  }
  return a1;
}

