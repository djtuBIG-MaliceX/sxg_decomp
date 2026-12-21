// sub_2F9E6 @ 0x2f9e6 size 0x6e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int *__usercall sub_2F9E6@<eax>(int *result@<eax>, int a2@<ecx>)
{
  int v2; // esi
  int v3; // edi
  _DWORD *v4; // ecx
  _DWORD *v5; // ebx
  _DWORD *v6; // ecx
  _DWORD *v7; // ebx
  int v8; // ecx
  bool v9; // zf
  int v10; // [esp+8h] [ebp-8h]
  int v11; // [esp+Ch] [ebp-4h]
  int v12; // [esp+Ch] [ebp-4h]

  v2 = dword_E8C88;
  v3 = dword_E8C90;
  if ( a2 != 0 )
  {
    v10 = a2;
    do
    {
      v4 = (_DWORD *)result[1];
      v5 = (_DWORD *)v2;
      if ( *result != 0 )
      {
        v11 = *result;
        do
        {
          *v5++ = *v4++;
          --v11;
        }
        while ( v11 != 0 );
      }
      v6 = (_DWORD *)result[3];
      v7 = (_DWORD *)v3;
      if ( result[2] != 0 )
      {
        v12 = result[2];
        do
        {
          *v7++ = *v6++;
          --v12;
        }
        while ( v12 != 0 );
      }
      v2 += 4 * *result;
      v8 = result[2];
      result += 4;
      v9 = v10-- == 1;
      v3 += 4 * v8;
    }
    while ( !v9 );
  }
  return result;
}

