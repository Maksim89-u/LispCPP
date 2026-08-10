template <typename T> Expr::Expr(Type type, T valueForData) {
    this->type = type;
    if (type == Type::List) {
        data = std::vector<Expr>{};
    }
    if (type == Type::Double) {
        data = double(valueForData);
    }
    if (type == Type::Integer) {
        data = int(valueForData);
    }
    data = valueForData;
}
