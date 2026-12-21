// sub_17D9B @ 0x17d9b size 0x77
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __userpurge sub_17D9B(int a1@<edx>, int a2@<edi>, int a3)
{
  int v3; // esi
  int v4; // ebx
  int v5; // esi
  int v6; // edx
  int v7; // [esp+0h] [ebp-8h]
  int v8; // [esp+4h] [ebp-4h]

  if ( a1 != 0 )
  {
    v3 = *(int *)((char *)&dword_6E0D8 + a2);
    v7 = sub_17BD9(a1, v3);
    v4 = sub_17BD9(16, v3);
    v5 = v4 * *(_DWORD *)(a2 + 65568);
    v8 = v6 >> 4;
    sub_173B3(6, 0, 1);
    for ( ; v8 != 0; --v8 )
    {
      (*(void (__stdcall **)(int, int))((char *)&dword_6E0FC + a2))(a3, v4);
      a3 += v5;
    }
    sub_173B3(6, v7, 0);
  }
}

