// sub_11BD4 @ 0x11bd4 size 0x56
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_11BD4(int this)
{
  sub_1050A(this, 4, 31, (int (__thiscall *)(int))sub_11600);
  sub_1050A(this + 124, 4, 31, (int (__thiscall *)(int))sub_11600);
  *(_DWORD *)(this + 248) = 0;
  *(_DWORD *)(this + 288) = 0;
  *(_DWORD *)(this + 252) = 22050;
  sub_12264((PRKMUTEX)(this + 256));
  *(_DWORD *)(this + 288) = 1;
  return this;
}

