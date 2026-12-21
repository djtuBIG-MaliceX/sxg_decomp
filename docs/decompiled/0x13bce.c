// PcNewPort @ 0x13bce size 0x6
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
// attributes: thunk
NTSTATUS __stdcall PcNewPort(PPORT *OutPort, const IID *const ClassID)
{
  return __imp_PcNewPort(OutPort, ClassID);
}

