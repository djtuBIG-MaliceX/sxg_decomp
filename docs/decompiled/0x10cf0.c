// sub_10CF0 @ 0x10cf0 size 0x86
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_10CF0(int this, unsigned int a2)
{
  struct _KMUTANT *v3; // ebx
  __int64 v4; // rax
  __int64 v6; // [esp-8h] [ebp-18h]

  v3 = (struct _KMUTANT *)(this + 428);
  sub_12274((PVOID)(this + 428));
  sub_109CA((_DWORD *)this);
  v4 = a2 * *(_QWORD *)(this + 8);
  v6 = *(unsigned int *)(this + 120);
  *(_QWORD *)(this + 8) = v4;
  *(_QWORD *)(this + 8) = v4 / v6;
  *(_DWORD *)(this + 32) = 0;
  *(_DWORD *)(this + 36) = 0;
  *(_DWORD *)(this + 120) = a2;
  *(_DWORD *)(this + 108) = 0;
  *(_DWORD *)(this + 116) = 0;
  *(_DWORD *)(this + 104) = a2 / 0x64;
  *(_DWORD *)(this + 112) = (a2 + 19) / 0x14;
  sub_12288(v3);
  sub_115B8(a2);
  return 0;
}

