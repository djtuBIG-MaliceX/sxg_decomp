// sub_18995 @ 0x18995 size 0x132
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_18995@<eax>(int a1@<eax>, float *a2, int a3, float *a4)
{
  _DWORD *v5; // ecx
  float *v8; // eax
  int v9; // edx
  float *v10; // ebx
  double v11; // st7
  double v12; // st7
  float *v13; // ebx
  float *v14; // edi
  float *v15; // esi
  double v16; // st7
  double v17; // st7
  float *v18; // ebx
  double v19; // st7
  double v20; // st7
  double v21; // st7
  float v23; // [esp+0h] [ebp-14h]
  float v24; // [esp+0h] [ebp-14h]
  float v25; // [esp+0h] [ebp-14h]
  float v26; // [esp+0h] [ebp-14h]
  float v27; // [esp+0h] [ebp-14h]
  float v28; // [esp+0h] [ebp-14h]
  int v29; // [esp+1Ch] [ebp+8h]

  sub_27F76(1);
  v5 = (_DWORD *)a3;
  v8 = (float *)a3;
  v9 = a1 >> 2;
  if ( a1 >> 2 != 0 )
  {
    v10 = (float *)(a3 + 4);
    v29 = v9;
    do
    {
      v11 = *a2 * 3.0 + *v8;
      v23 = v11;
      sub_27FDC(v23, 4.0);
      *a4 = v11;
      v12 = a2[1] * 3.0 + *v10;
      v24 = v12;
      sub_27FDC(v24, 4.0);
      a4[1] = v12;
      v13 = a2;
      v14 = a2 + 2;
      v15 = a4 + 2;
      v16 = *v14 + *v13;
      v25 = v16;
      sub_27FDC(v25, 2.0);
      *v15 = v16;
      v17 = v14[1] + v13[1];
      v26 = v17;
      sub_27FDC(v26, 2.0);
      v15[1] = v17;
      v18 = v14;
      v19 = *v14;
      v14 += 2;
      v15 += 2;
      v20 = v19 * 3.0 + *v14;
      v27 = v20;
      sub_27FDC(v27, 4.0);
      *v15 = v20;
      v21 = v18[1] * 3.0 + v14[1];
      v28 = v21;
      sub_27FDC(v28, 4.0);
      v15[1] = v21;
      v8 = v14;
      v15 += 2;
      *v15 = *v14;
      v10 = v14 + 1;
      v15[1] = v14[1];
      a2 = v14 + 2;
      a4 = v15 + 2;
      --v29;
    }
    while ( v29 != 0 );
    v5 = (_DWORD *)a3;
  }
  *v5 = *(_DWORD *)v8;
  v5[1] = *((_DWORD *)v8 + 1);
  return sub_27F76(0);
}

