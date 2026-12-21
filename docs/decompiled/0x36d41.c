// sub_36D41 @ 0x36d41 size 0x200
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_36D41(_BYTE *a1, int a2)
{
  char v4; // al
  char v5; // al
  int result; // eax
  int v7; // edi
  int v8; // edi
  int v9; // eax
  int v10; // edi
  _WORD *v11; // ecx
  char v12; // al
  char *v13; // ebx
  char v14; // cf
  int v15; // ecx
  char *v16; // edi
  int j; // ecx
  _DWORD v18[2]; // [esp+Ch] [ebp-20h] BYREF
  _DWORD v19[2]; // [esp+14h] [ebp-18h] BYREF
  int v20; // [esp+1Ch] [ebp-10h]
  int v21; // [esp+20h] [ebp-Ch]
  int i; // [esp+24h] [ebp-8h]
  _WORD *v23; // [esp+28h] [ebp-4h]
  int v24; // [esp+34h] [ebp+8h]
  __int16 v25; // [esp+38h] [ebp+Ch]

  if ( a1[204] != 1 )
  {
    *(_BYTE *)(a2 + 17) = 0;
    if ( a1[96] == 0 )
    {
      *(_BYTE *)(a2 + 10) = 0;
      goto LABEL_9;
    }
    *(_BYTE *)(a2 + 11) = a1[203];
    *(_BYTE *)(a2 + 12) = *(_BYTE *)a2;
    goto LABEL_4;
  }
  v4 = sub_36BFC((int)a1, a2);
  *(_BYTE *)(a2 + 17) = v4;
  *(_BYTE *)(a2 + 11) = a1[193];
  *(_BYTE *)(a2 + 12) = *(_BYTE *)a2;
  if ( a1[3] != a1[200] )
  {
LABEL_4:
    *(_BYTE *)(a2 + 13) = 1;
    goto LABEL_5;
  }
  *(_BYTE *)(a2 + 13) = v4 != 1;
LABEL_5:
  *(_BYTE *)(a2 + 10) = sub_36CB1((_BYTE *)a2);
LABEL_9:
  sub_3A1EF(a1, a2);
  if ( a1[12] == 64 && a1[13] == 64 )
    v5 = *(_BYTE *)(a2 + 2);
  else
    v5 = sub_3CA24(a1, *(_BYTE *)(a2 + 2));
  *(_BYTE *)(a2 + 3) = v5;
  result = sub_3B06F(a1, v18, a2);
  v7 = result;
  v21 = result;
  if ( (__int16)result > 0 )
  {
    if ( *(_BYTE *)(a2 + 17) == 1 )
      sub_36C58(*(_WORD *)(a2 + 18));
    if ( a1[6] == 0 )
      sub_36B27((int)a1, (_BYTE *)a2);
    result = sub_3C901(a1, v19, v7);
    if ( (_WORD)result != 0 )
    {
      v25 = 0;
      v20 = sub_3ACAF(a1, *(_BYTE *)a2);
      if ( (__int16)v7 > 0 )
      {
        v8 = 0;
        v23 = a1 + 214;
        for ( i = 0; ; v8 = i )
        {
          v24 = *(_DWORD *)((char *)v18 + v8);
          sub_3BE91(v24, a2);
          sub_3BF26(a1, v24, a2, 0);
          v9 = sub_3F56F(v24, *(char *)(a2 + 6), a1);
          v10 = *(_DWORD *)((char *)v19 + v8);
          *(_DWORD *)(a2 + 36) = v9;
          *(_WORD *)(a2 + 22) = v25;
          sub_3A1B4(v10, a2);
          *(_BYTE *)(v10 + 125) = a1[221];
          *(_BYTE *)(v10 + 132) = 0x80;
          *(_BYTE *)(v10 + 127) = *(_BYTE *)(a2 + 3);
          *(_BYTE *)(v10 + 126) = *(_BYTE *)a2;
          sub_37AD2(v10, v24, a2);
          sub_39560(v10);
          v11 = v23;
          ++v25;
          ++v23;
          i += 4;
          *(_BYTE *)(v10 + 135) = v20;
          *v11 = *(_WORD *)v10;
          if ( v25 >= (__int16)v21 )
            break;
        }
        LOWORD(v7) = v21;
      }
      sub_3C9AE(v19, v7);
      v12 = *(_BYTE *)a2;
      a1[204] = 0;
      a1[203] = v12;
      a1[200] = a1[3];
      if ( (__int16)v7 < 2 )
      {
        v13 = &a1[2 * (__int16)v7 + 214];
        v14 = (2 - v7) & 1;
        v15 = (unsigned __int16)(2 - v7) >> 1;
        memset(v13, 0xFFu, 4 * v15);
        v16 = &v13[4 * v15];
        for ( j = v14; j != 0; --j )
        {
          *(_WORD *)v16 = -1;
          v16 += 2;
        }
      }
      return sub_356C5();
    }
  }
  return result;
}

