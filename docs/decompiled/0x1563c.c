// sub_1563C @ 0x1563c size 0xe9
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1563C(unsigned int a1, int a2)
{
  _DWORD *v2; // esi
  int v3; // edi
  unsigned int v4; // ecx
  unsigned int v5; // edx
  int result; // eax
  unsigned int v7; // ecx
  unsigned int *v8; // ecx
  unsigned int v9; // eax
  unsigned int v10; // ebx
  _DWORD *v11; // edi
  _DWORD *v12; // ecx
  unsigned int v13; // eax
  bool v14; // zf
  char *v15; // ecx
  _DWORD *v16; // ecx
  int v17; // eax
  char v18[4]; // [esp+Ch] [ebp-48h] BYREF
  unsigned int v19; // [esp+10h] [ebp-44h]
  __int64 v20; // [esp+4Ch] [ebp-8h]

  v2 = (_DWORD *)dword_5735C;
  do
  {
    v3 = v2[5];
    v4 = *(_DWORD *)(v3 + 8);
    v5 = v2[3];
    LODWORD(v20) = v2[2];
    result = (__PAIR64__(*(_DWORD *)(v3 + 12), v20) + __PAIR64__(v5, v4)) >> 32;
    v7 = v20 + v4;
    HIDWORD(v20) = v5;
    if ( result > a2 )
      goto LABEL_14;
    if ( result >= a2 )
    {
LABEL_13:
      if ( v7 > a1 )
      {
LABEL_14:
        v2 = (_DWORD *)v2[1];
        continue;
      }
    }
    while ( 1 )
    {
      v8 = (unsigned int *)v2[5];
      v9 = v8[1];
      if ( v9 <= 4 )
      {
        v10 = *v8;
        v11 = v8 + 5;
        if ( v9 != dword_56F10 )
        {
          dword_56F10 = v8[1];
          sub_15B50(17, (PCSZ)0x60, 245);
        }
        if ( v10 > 4 )
        {
          *(_DWORD *)v18 = v11;
          v19 = v10;
          sub_15B50(17, (PCSZ)0x61, (char)v18);
        }
        else
        {
          sub_15B50(17, (PCSZ)0x60, *v11);
        }
      }
      v12 = (_DWORD *)v2[5];
      v13 = (*v12 + 27) & 0xFFFFFFF8;
      v14 = v2[4] == v13;
      v2[4] -= v13;
      if ( v14 )
        break;
      v15 = (char *)v12 + v13;
      v2[5] = v15;
      result = (unsigned __int64)(v20 + *((_QWORD *)v15 + 1)) >> 32;
      v7 = v20 + *((_DWORD *)v15 + 2);
      if ( result >= a2 )
      {
        if ( result > a2 )
          goto LABEL_14;
        goto LABEL_13;
      }
    }
    v16 = v2;
    v17 = *v2;
    v14 = *v2 == 0;
    v2 = (_DWORD *)v2[1];
    if ( v14 )
    {
      dword_5735C = (int)v2;
      if ( v2 != nullptr )
        *v2 &= v17;
    }
    else
    {
      *(_DWORD *)(v17 + 4) = v2;
      if ( v2 != nullptr )
        *v2 = *v16;
    }
    result = sub_27F17(v16);
  }
  while ( v2 != nullptr );
  return result;
}

