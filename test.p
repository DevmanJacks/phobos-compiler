
interface AstNode
{
    Start() -> Int32
    Length() -> Int32
}

struct BinaryExpression
{
    Left:  Expression
    Op:    Token
    Right: Expression
}

func BinaryExpression.Start() -> Int32
{
    return Left.Start()
}