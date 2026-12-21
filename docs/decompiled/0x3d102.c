// sub_3D102 @ 0x3d102 size 0x13f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3D102(int a1)
{
  int v1; // eax
  unsigned __int16 v2; // cx
  char v3; // dl
  unsigned __int8 v4; // bl
  unsigned __int8 v5; // dl
  char *v6; // ecx
  char *v7; // esi
  int v8; // edi
  char v9; // al
  bool v10; // zf
  int v12; // [esp+0h] [ebp-Ch]
  char *v13; // [esp+4h] [ebp-8h]
  unsigned __int8 v14; // [esp+8h] [ebp-4h]
  char v15; // [esp+17h] [ebp+Bh]

  v1 = a1;
  *(_BYTE *)(*(unsigned __int16 *)(a1 + 292) + a1 + 330) = *(_BYTE *)(a1 + 313);
  v2 = *(_WORD *)(a1 + 292);
  if ( v2 >= 3u )
  {
    v3 = *(_BYTE *)(a1 + 332);
    *(_WORD *)(a1 + 292) = v2 - 1;
    v4 = *(_BYTE *)(a1 + 331);
    v15 = v3;
    v5 = *(_BYTE *)(v1 + 333);
    v14 = v5;
    if ( v4 >= 0xDu && v4 <= 0x5Bu )
    {
      v6 = &byte_502C8[*(_BYTE *)(v1 + 330) & 0xF];
      v13 = v6;
      v12 = 4;
      do
      {
        LOWORD(v1) = (unsigned __int8)*v6;
        if ( (unsigned __int16)v1 < 0x7Fu )
        {
          LOBYTE(v1) = *v6;
          v7 = &byte_CF260[288 * (unsigned __int8)*v6];
          if ( (unsigned __int8)v7[7] > 1u )
          {
            v8 = *((_DWORD *)v7 + 61);
            switch ( v15 )
            {
              case 7:
                *(_BYTE *)(16 * v4 + v8 - 206) = sub_3D0C1((int)v7, v4, v14);
                break;
              case 10:
                v9 = v5;
                if ( v5 == 0 )
                  v9 = 1;
                *(_BYTE *)(16 * v4 + v8 - 204) = v9;
                break;
              case 91:
                *(_BYTE *)(16 * v4 + v8 - 203) = v5;
                break;
              case 93:
                *(_BYTE *)(16 * v4 + v8 - 202) = v5;
                break;
              default:
                break;
            }
            LOBYTE(v1) = sub_34342(v7[7]);
            v5 = v14;
            v6 = v13;
          }
        }
        v6 += 16;
        v10 = v12-- == 1;
        v13 = v6;
      }
      while ( !v10 );
    }
  }
  else
  {
    *(_WORD *)(a1 + 292) = v2 + 1;
  }
  return v1;
}

