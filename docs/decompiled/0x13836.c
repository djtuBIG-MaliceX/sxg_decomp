// sub_13836 @ 0x13836 size 0x4a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_13836(int a1, const char *a2, unsigned int a3, __int64 a4)
{
  __int64 v5; // kr00_8

  sub_12274((PVOID)(a1 + 160));
  sub_157AD(a2, a3, a4, HIDWORD(a4));
  sub_12288((PRKMUTEX)(a1 + 160));
  v5 = a4 + a3;
  *(_QWORD *)(a1 + 128) = v5;
  return HIDWORD(v5);
}

