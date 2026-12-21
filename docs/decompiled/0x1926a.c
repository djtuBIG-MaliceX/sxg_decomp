// sub_1926A @ 0x1926a size 0xfc
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1926A(int a1, int a2, int a3, int a4)
{
  char *v4; // esi
  int v5; // edi
  int v6; // ecx
  __int64 v7; // mm3
  int v9; // edi
  int v10; // ebx
  char *v11; // [esp+Ch] [ebp-4h]
  int v12; // [esp+Ch] [ebp-4h]
  char *v13; // [esp+18h] [ebp+8h]
  int v14; // [esp+1Ch] [ebp+Ch]

  if ( a2 != 0 )
  {
    v9 = a1;
    v10 = 4;
    if ( a4 == 4 )
    {
      do
      {
        sub_19052(v9, a2 - a1 + v9, a3);
        v9 += 0x2000;
        --v10;
      }
      while ( v10 != 0 );
    }
    else
    {
      v12 = a2 - a1;
      v13 = (char *)&unk_C95E8;
      do
      {
        sub_19206(a4, a3, v9, (int)v13, (int)&unk_C75E8);
        sub_19052((int)&unk_C75E8, v9 + v12, a3);
        v13 += 16;
        v9 += 0x2000;
      }
      while ( (int)v13 < (int)byte_C9628 );
    }
    return a2;
  }
  else
  {
    v14 = a1;
    if ( a4 != 4 )
    {
      v11 = (char *)&unk_C95E8;
      do
      {
        sub_19206(a4, a3, v14, (int)v11, (int)&unk_C75E8);
        sub_27F76(1);
        v4 = (char *)&unk_C75E8 + 4 * a3;
        v5 = v14 + 4 * a3;
        v6 = -a3;
        do
        {
          v7 = *(_QWORD *)&v4[4 * v6 + 8];
          *(_QWORD *)(v5 + 4 * v6) = *(_QWORD *)&v4[4 * v6];
          *(_QWORD *)(v5 + 4 * v6 + 8) = v7;
          v6 += 4;
        }
        while ( v6 != 0 );
        _m_empty();
        sub_27F76(0);
        v11 += 16;
        v14 += 0x2000;
      }
      while ( (int)v11 < (int)byte_C9628 );
    }
    return a1;
  }
}

