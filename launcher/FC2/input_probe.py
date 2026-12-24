"""Shared live-input model. Engines supply action bindings and pressed tokens."""

def active_actions(bindings, pressed):
    """Return the stable action IDs whose assigned input is currently held."""
    return frozenset(action for action, token in bindings.items()
                     if token is not None and token in pressed)

