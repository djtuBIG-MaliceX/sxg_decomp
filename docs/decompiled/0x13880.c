// sub_13880 @ 0x13880 size 0x7c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_13880(int a1, __int64 a2, int a3)
{
  unsigned int v3; // edi
  __int64 v4; // rax
  int v6; // [esp-14h] [ebp-20h]
  __int64 v7; // [esp+4h] [ebp-8h] BYREF

  (*(void (__stdcall **)(_DWORD, __int64 *))(**(_DWORD **)(a1 + 36) + 12))(*(_DWORD *)(a1 + 36), &v7);
  if ( a3 != 0 )
  {
    v3 = *(_DWORD *)(a1 + 60);
    v4 = a2 / 1000 * v3 / 10000;
    v6 = *(_DWORD *)(a1 + 36);
    *(_QWORD *)(a1 + 120) = v4;
    sub_13744((unsigned int *)(a1 + 88), v6, v3, v4, HIDWORD(v4));
  }
  else
  {
    sub_13816((_QWORD *)(a1 + 88), a2, v7);
  }
  return 0;
}

