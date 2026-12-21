// sub_17A14 @ 0x17a14 size 0x196
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_17A14@<eax>(int a1@<eax>, int a2, unsigned int a3)
{
  int *v4; // ebx
  int v5; // edi
  unsigned int *v6; // ebx
  unsigned int v7; // eax
  unsigned int v8; // ecx
  int v9; // edi
  int v10; // ecx
  int v11; // eax
  unsigned int *v12; // esi
  int v14; // [esp+Ch] [ebp-18h]
  unsigned int v15; // [esp+10h] [ebp-14h]
  int *v16; // [esp+14h] [ebp-10h]
  _DWORD *v17; // [esp+18h] [ebp-Ch]
  int v18; // [esp+1Ch] [ebp-8h]
  int v19; // [esp+20h] [ebp-4h]
  int v20; // [esp+20h] [ebp-4h]

  sub_173B3(3, 0, 1);
  v14 = 1;
  if ( a3 != 0 )
  {
    sub_1663B(a1, a2, *(int *)((char *)&dword_6E0F0 + a1), 0, 1);
    v19 = 0;
    if ( *(int *)((char *)&dword_6E0B4 + a1) > 0 )
    {
      v14 = 0;
      v4 = (int *)((char *)dword_6B830 + a1);
      do
      {
        v5 = *v4;
        *(_DWORD *)(v5 + 12) = 0;
        *(_DWORD *)(v5 + 8) = a2;
        *(_DWORD *)(v5 + 16) = a3;
        (*(void (__stdcall **)(int))(v5 + 360))(v5);
        if ( (*(_BYTE *)(v5 + 26) & 2) != 0 )
        {
          sub_16A5C(a1, v19);
        }
        else
        {
          ++v19;
          ++v4;
        }
      }
      while ( v19 < *(int *)((char *)&dword_6E0B4 + a1) );
    }
    v16 = (int *)((char *)dword_6B030 + a1);
    v18 = 1;
    v15 = 0;
    v20 = 0;
    v6 = (unsigned int *)((char *)&unk_6C034 + a1);
    v17 = (int *)((char *)dword_6E070 + a1);
    do
    {
      if ( v18 == 0 )
      {
        ++v17;
        v18 = 1;
      }
      if ( (v18 & *v17) != 0 )
      {
        v7 = *v6;
        ++v15;
        v8 = a3;
        v14 = 0;
        if ( *v6 != 0 )
        {
          if ( a3 <= v7 )
          {
            *v6 = v7 - a3;
            v8 = 0;
          }
          else
          {
            v8 = a3 - v7;
            *v6 = 0;
          }
        }
        if ( v8 != 0 )
        {
          v9 = *v16;
          *(_DWORD *)(v9 + 8) = a2;
          *(_DWORD *)(v9 + 16) = v8;
          *(_DWORD *)(v9 + 12) = a3 - v8;
          (*(void (__stdcall **)(int))(v9 + 360))(v9);
          if ( (*(_BYTE *)(v9 + 26) & 2) != 0 )
            sub_16A20(a1, v20);
          v10 = *(_DWORD *)(v9 + 272);
          if ( v10 < 2 )
          {
            v11 = *(_DWORD *)(v9 + 64);
            if ( v11 < *(_DWORD *)(v9 + 4 * v10 + 276) && v11 > 100597760 )
              sub_16D60(a1, v20);
          }
        }
      }
      sub_16858(a1, v20++);
      ++v16;
      v18 *= 2;
      v6 += 2;
    }
    while ( v20 < 512 );
    sub_1663B(a1, 0, 0, a3, 0);
    *(int *)((char *)&dword_6E0C0 + a1) = v15;
    v12 = (unsigned int *)((char *)&unk_6E0C4 + a1);
    if ( v15 > *v12 )
      *v12 = v15;
  }
  sub_173B3(3, a3, 0);
  return v14;
}

