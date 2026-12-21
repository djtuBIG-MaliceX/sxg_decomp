// sub_16C15 @ 0x16c15 size 0xc9
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_16C15(int a1)
{
  int result; // eax
  int v3; // edx
  int v4; // edi
  int v5; // ebx
  int v6; // esi
  int i; // [esp+Ch] [ebp-14h]
  char *v8; // [esp+10h] [ebp-10h]
  _DWORD *v9; // [esp+14h] [ebp-Ch]
  int v10; // [esp+18h] [ebp-8h]
  int v11; // [esp+1Ch] [ebp-4h]
  _DWORD *v12; // [esp+28h] [ebp+8h]

  v8 = (char *)dword_6B030 + a1;
  v9 = (int *)((char *)&dword_6C030 + a1);
  result = -1;
  v11 = 0;
  v10 = 1;
  v12 = (int *)((char *)dword_6E070 + a1);
  for ( i = 512; i != 0; --i )
  {
    if ( v10 == 0 )
    {
      ++v12;
      v10 = 1;
    }
    if ( (v10 & *v12) != 0 )
    {
      if ( result >= 0 )
      {
        v3 = 8 * result + 442416;
        if ( *v9 >= *(_DWORD *)(v3 + a1) )
        {
          if ( *v9 != *(_DWORD *)(v3 + a1) )
            goto LABEL_15;
          v4 = *(_DWORD *)(*(_DWORD *)v8 + 272);
          v5 = *(_DWORD *)(4 * result + 438320 + a1);
          if ( v4 <= *(_DWORD *)(v5 + 272) )
          {
            if ( v4 != *(_DWORD *)(v5 + 272) )
              goto LABEL_15;
            v6 = *(_DWORD *)(*(_DWORD *)v8 + 64);
            if ( v4 != 0 )
            {
              if ( v6 >= *(_DWORD *)(v5 + 64) )
                goto LABEL_15;
            }
            else if ( v6 <= *(_DWORD *)(v5 + 64) )
            {
              goto LABEL_15;
            }
          }
        }
      }
      result = v11;
    }
LABEL_15:
    ++v11;
    v9 += 2;
    v8 += 4;
    v10 *= 2;
  }
  return result;
}

