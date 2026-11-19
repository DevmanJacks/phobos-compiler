
interface Stream {
    ReadBytes(bytes: bytesToRead: Int) -> []Byte
    Write(bytes: []Byte, bytesToWrite: Int)
}

func ReadLine(reader: StreamReader) {

}

func ReadBytes(reader: BinaryReader, bytesToRead: Int) -> []Byte {

}

func Parser.ParseDecl() -> Decl {
    switch currToken.Kind {
        case Token.Var
    }
}

func Parser.Parse() {
    while currToken.Kind != Token.EOF {
        decl := p.ParseDecl()
    }
}