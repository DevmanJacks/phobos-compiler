
// Phobos

interface Any { }

interface Stringable { ToString() -> String }

interface Hashable { Hash() -> Int32 }

// IO

enum IOError
{
    None,           // 0: Operation succeeded
    EOF,            // Clean end-of-stream reached
    StreamNotOpen,
    NotFound,
    PermissionDenied,
    UnexpectedEOF,
    Unknown
}

interface Reader
{
    Read(buffer: []Char) -> (length: UInt32, error: IOError)
}

func ReadAllText(path: String) -> (text: String, error: IOError)
{

}

// Compiler

// Ast

interface AstNode
{
    Start() -> UInt32
    End() -> UInt32
}

struct BinaryExpression
{
    Left:  Expression
    Op:    Token
    Right: Expression
}

func BinaryExpression.End() -> UInt32
{
    return Right.End()
}

func BinaryExpression.Start() -> UInt32
{
    return Left.Start()
}

struct ErrorNode
{
    Start: UInt32
    End:   UInt32
}

func ErrorNode.Start() -> UInt32
{
    return Start
}

func ErrorNode.End() -> UInt32
{
    return End
}