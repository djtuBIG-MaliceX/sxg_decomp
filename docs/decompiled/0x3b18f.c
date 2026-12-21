// sub_3B18F @ 0x3b18f size 0xda
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __usercall sub_3B18F@<al>(int a1@<eax>)
{
  _BYTE *v1; // ecx
  unsigned __int8 v2; // dl
  unsigned __int8 *v3; // esi
  unsigned __int8 v4; // dl
  unsigned __int8 v5; // cl
  unsigned __int8 v6; // dl
  unsigned __int8 v7; // bl
  unsigned __int16 v8; // cx
  unsigned __int8 v9; // dl
  int v10; // ebp
  unsigned __int8 v11; // bl
  int v12; // ecx
  int v13; // esi
  unsigned __int8 v14; // cl
  unsigned __int8 v15; // dl

  v1 = *(_BYTE **)(a1 + 276);
  v2 = v1[9];
  if ( (v2 & 2) != 0 )
  {
    v6 = v2 >> 4;
    if ( v6 != 0 )
    {
      if ( v6 < 0xFu )
      {
        v10 = v6 + 1;
        v11 = 0;
        if ( v6 != -1 )
        {
          v12 = 0;
          do
          {
            v13 = v12 + a1;
            v14 = *(_BYTE *)(v12 + a1 + 260);
            v15 = *(_BYTE *)(v13 + 256);
            if ( v15 < v14 || (v14 = *(_BYTE *)(v13 + 264)) < v15 )
              *(_BYTE *)(v13 + 256) = v14;
            v12 = ++v11;
          }
          while ( v11 < v10 );
        }
      }
    }
    else
    {
      v7 = *(_BYTE *)(a1 + 261);
      v8 = *(unsigned __int8 *)(a1 + 257) + (*(unsigned __int8 *)(a1 + 256) << 7);
      v9 = *(_BYTE *)(a1 + 260);
      if ( (unsigned __int16)(v7 + (v9 << 7)) >= v8
        || (v9 = *(_BYTE *)(a1 + 264), (unsigned __int16)((v7 = *(_BYTE *)(a1 + 265)) + (v9 << 7)) < v8) )
      {
        *(_BYTE *)(a1 + 256) = v9;
        *(_BYTE *)(a1 + 257) = v7;
      }
    }
  }
  else
  {
    v3 = (unsigned __int8 *)(a1 + 256);
    v4 = *(_BYTE *)(a1 + 256);
    LOBYTE(a1) = v1[10];
    if ( v4 >= (unsigned __int8)a1 )
    {
      v5 = v1[11];
      if ( v5 < v4 )
        *v3 = v5;
    }
    else
    {
      *v3 = a1;
    }
  }
  return a1;
}

