// sub_3D687 @ 0x3d687 size 0xe2
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3D687(int a1)
{
  int result; // eax
  unsigned __int16 v2; // cx
  unsigned int v3; // edx
  char *v4; // edi
  char *v5; // esi
  int j; // ecx
  char v7; // bl
  int v8; // [esp+0h] [ebp-Ch]
  int i; // [esp+4h] [ebp-8h]
  char *v10; // [esp+8h] [ebp-4h]
  char *v11; // [esp+14h] [ebp+8h]

  result = a1;
  v2 = *(_WORD *)(a1 + 292);
  if ( v2 < 0xFu )
  {
    *(_BYTE *)(v2 + a1 + 330) = *(_BYTE *)(a1 + 313);
    if ( ++*(_WORD *)(a1 + 292) < 0xFu )
      return result;
    v10 = byte_502C8;
    v8 = 16;
    v3 = *(_BYTE *)(a1 + 332) & 0x7F | ((*(_BYTE *)(a1 + 331) & 0x7F | ((*(_BYTE *)(a1 + 330) & 3) << 7)) << 7);
    do
    {
      if ( (v3 & 1) != 0 )
      {
        v11 = v10;
        for ( i = 4; i != 0; --i )
        {
          if ( (unsigned __int8)*v11 < 0x7Fu )
          {
            v4 = &byte_CF260[288 * (unsigned __int8)*v11 + 58];
            v5 = (char *)(result + 333);
            for ( j = 12; j != 0; --j )
            {
              v7 = *v5++;
              *v4++ = v7;
            }
          }
          v11 += 16;
        }
      }
      ++v10;
      v3 >>= 1;
      --v8;
    }
    while ( v8 != 0 );
  }
  *(_DWORD *)(result + 284) = sub_34EBC;
  return result;
}

