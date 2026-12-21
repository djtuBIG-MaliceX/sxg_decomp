// sub_18AC7 @ 0x18ac7 size 0x93
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_18AC7@<eax>(int a1@<eax>, float *a2, _DWORD *a3, float *a4)
{
  int v5; // ebx
  _DWORD *v6; // ecx
  float *v9; // eax
  double v10; // st7
  double v11; // st7
  _DWORD *v12; // esi
  float v14; // [esp+0h] [ebp-18h]
  float v15; // [esp+0h] [ebp-18h]
  float *v16; // [esp+14h] [ebp-4h]

  sub_27F76(1);
  v5 = a1 >> 1;
  v6 = a3;
  v9 = (float *)a3;
  v16 = (float *)a3;
  if ( v5 != 0 )
  {
    do
    {
      v10 = *a2 + *v9;
      v14 = v10;
      sub_27FDC(v14, 2.0);
      *a4 = v10;
      v11 = v16[1] + a2[1];
      v15 = v11;
      sub_27FDC(v15, 2.0);
      a4[1] = v11;
      v12 = a4 + 2;
      *v12 = *(_DWORD *)a2;
      v12[1] = *((_DWORD *)a2 + 1);
      v16 = a2;
      v9 = a2;
      a2 += 2;
      a4 = (float *)(v12 + 2);
      --v5;
    }
    while ( v5 != 0 );
    v6 = a3;
  }
  *v6 = *(_DWORD *)v9;
  v6[1] = *((_DWORD *)v9 + 1);
  return sub_27F76(0);
}

