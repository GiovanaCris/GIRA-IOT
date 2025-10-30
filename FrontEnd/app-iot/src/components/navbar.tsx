import nav from '../styles/Navbar.module.css';
import { Link } from 'react-router-dom';

export function Navbar() {
    return (
        <nav className={nav.nav_container}>
            <ul className={nav.lista}>
                <li>
                    <Link to="sensores" className={nav.link}>Sensores</Link>
                </li>
                <li>
                    <Link to="ambiente" className={nav.link}>Ambientes</Link>
                </li>
                <li>
                    <Link to="historico" className={nav.link}>Históricos</Link>
                </li>
            </ul>
        </nav>
    );
}