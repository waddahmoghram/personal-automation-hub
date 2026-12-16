"""The status tool must not count approvals that have already expired."""

from __future__ import annotations

from personal_automation_hub.policy import Origin
from tests.conftest import AppFactory


def test_status_does_not_count_expired_approvals(make_app: AppFactory) -> None:
    app = make_app()
    app.approvals.create(tool="x", args={}, summary="s", origin="assistant")
    with app.ctx.db.session() as conn:
        conn.execute("UPDATE approvals SET expires_at = '2020-01-01T00:00:00+00:00'")
    outcome = app.dispatcher.call("personal_automation_hub_status", {}, Origin.HUMAN)
    assert outcome.data["pending_approvals"] == 0
