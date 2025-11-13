import { Link } from 'react-router-dom';
import styles from '../styles/Header.module.css';
import logo from '../assets/logo.png';
// import { Link } from 'react-router-dom';

export function Header() {
    return (
        <header className={styles.container}>
            <div className={styles.content_header}>
                <Link to="/app/home">
                    <img className={styles.logo} src={logo} />
                </Link>
                {/* <nav className={styles.navegacao_header}>
                    <ul className={styles.lista}>
                        <li>
                            <Link to="home" className={styles.link}>HOME</Link>
                        </li>
                        <li>
                            <Link to="login" className={styles.link}>LOGIN</Link>
                        </li>
                        <li>
                            <Link to="sobre_nos" className={styles.link}>SOBRE NÓS</Link>
                        </li>
                    </ul>
                </nav> */}
            </div>
        </header>
    )
}