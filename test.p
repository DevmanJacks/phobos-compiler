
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

func BinaryExpression.Start() -> UInt32
{
    return Left.Start()
}