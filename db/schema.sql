CREATE TABLE users (
    id SERIAL PRIMARY KEY,
    email TEXT UNIQUE NOT NULL,
    name TEXT NOT NULL
);


CREATE TABLE groups (
    id SERIAL PRIMARY KEY,
    name TEXT NOT NULL
);


CREATE TABLE group_members (
    group_id INT,
    user_id INT,
    PRIMARY KEY (group_id, user_id),
    FOREIGN KEY (group_id) REFERENCES groups(id) on delete CASCADE,
    FOREIGN KEY (user_id) REFERENCES users(id) on delete CASCADE,
);

CREATE TABLE expenses (
    id SERIAL PRIMARY KEY,
    group_id INT,
    paid_by INT,
    amount INT NOT NULL,
    description TEXT,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (group_id) REFERENCES groups(id) on delete RESTRICT,
    FOREIGN KEY (paid_by) REFERENCES users(id) on delete SET NULL,
);

CREATE TABLE expense_splits (
    expense_id INT,
    user_id INT,
    amount INT NOT NULL,
    split_type TEXT,
    PRIMARY KEY (expense_id, user_id),
    FOREIGN KEY (expense_id) REFERENCES expenses(id) on delete CASCADE,
    FOREIGN KEY (user_id) REFERENCES users(id) on delete CASCADE,
);

CREATE TABLE balances (
    from_user INT NOT NULL,
    to_user INT NOT NULL,
    group_id INT NOT NULL,
    amount INT NOT NULL,
    PRIMARY KEY (from_user, to_user, group_id),

    FOREIGN KEY (from_user)REFERENCES users(id) ON DELETE RESTRICT,

    FOREIGN KEY (to_user) REFERENCES users(id) ON DELETE RESTRICT,

    FOREIGN KEY (group_id) REFERENCES groups(id) ON DELETE RESTRICT,
);