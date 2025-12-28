set enable-bracketed-paste off
set style enable off
set disassembly-flavor intel

define r
    target exec
    !make
    target exec ./alloc
    symbol-file ./alloc
end
