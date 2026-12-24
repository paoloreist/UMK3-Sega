"""Recover the bundled default with the Radmin create-only operation."""
from default_network import selected
from peer import NetworkJoinRejected, NetworkMembershipTimeout


def connect_room(factory, profile, role, network, *, create, stop, notify):
    try:
        return factory(profile, role, dict(network), create=create)
    except NetworkJoinRejected:
        if role != 1 or create or not selected(network) or stop.is_set():
            raise

    # The service rejects duplicate names. Reuse the preset verbatim and
    # reconcile a concurrent creation by joining the existing group.
    notify("Comprobando si se puede recuperar Genszero…")
    try:
        return factory(profile, role, dict(network), create=True)
    except (NetworkJoinRejected, NetworkMembershipTimeout, OSError):
        if stop.is_set():
            raise
        notify("Verificando la entrada a Genszero…")
        return factory(profile, role, dict(network), create=False)
