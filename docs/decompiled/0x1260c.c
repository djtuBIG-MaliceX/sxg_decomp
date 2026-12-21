// sub_1260C @ 0x1260c size 0x28
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1260C(int a1, int a2, int a3, int a4, _DWORD *a5)
{
  *(_DWORD *)(a1 + 16) = a4;
  (*(void (__stdcall **)(int))(*(_DWORD *)a4 + 4))(a4);
  *a5 = 0;
  sub_12264((PRKMUTEX)(a1 + 24));
  return 0;
}

